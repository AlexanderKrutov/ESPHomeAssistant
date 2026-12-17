#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

#include "ESPHomeAssistant.h"

namespace {
    // WiFi and MQTT client instances
    WiFiClient          _wifiClient;
    PubSubClient        _mqtt;

    // MQTT connection parameters
    String              _mqttServer;
    int                 _mqttPort;
    String              _mqttUser;
    String              _mqttPassword;
    int                 _mqttReportPeriod = 10;

    // Timing and connection state
    unsigned long       _mqttLastUpdatedTimestamp = 0;
    bool                _homeAssistantIsConnected = false;

    // Home Assistant online status topic
    String _haOnlineTopic = "homeassistant/status";

    // Device to be registered (initialized to nullptr for safety)
    HA::Device* _device = nullptr;

    // Logger callback (nullptr means use Serial)
    HA::LogCallback _logCallback = nullptr;

    // Topic subscription and payload structures
    struct TopicSubscription {
        String topic;
        void (*handler)(String message);
    };

    struct TopicPayload {
        String topic;
        String message;
    };

    // Topic subscriptions and pending payloads (protected by mutex)
    std::vector<TopicSubscription> _subscriptions;
    std::vector<TopicPayload> _payloads;

    // Mutex for thread-safe access to subscriptions and payloads
    portMUX_TYPE _mux = portMUX_INITIALIZER_UNLOCKED;

    /**
     * @brief Enter critical section for thread-safe operations.
     */
    void enterCritical() {
        portENTER_CRITICAL(&_mux);
    }

    /**
     * @brief Exit critical section.
     */
    void exitCritical() {
        portEXIT_CRITICAL(&_mux);
    }

    /**
     * @brief Log a message using custom callback or Serial.
     * @param message Message to log.
     */
    void log(const String& message) {
        if (_logCallback != nullptr) {
            _logCallback(message);
        } else {
            Serial.println(message);
        }
    }

    /**
     * @brief Publish Home Assistant discovery messages for all device components.
     * @note Sends device config, availability topic, and component discovery payloads.
     */
    void mqttHomeAssistantDiscovery() {
        if (!_mqtt.connected()) {
            _homeAssistantIsConnected = false;
            return;
        }

        if (_device == nullptr) {
            log("ERROR - Device not initialized, skipping discovery.");
            return;
        }

        String strPayload = _device->serializeToJson();

        // Send device discovery message
        _mqtt.publish(_device->getDiscoveryTopic().c_str(), strPayload.c_str(), true);

        // Send device online availability message
        _mqtt.publish(_device->getAvailabilityTopic().c_str(), "online", true);

        log("Home Assistant discovery message has been sent.");

        // Reset timestamp to allow immediate state update
        _mqttLastUpdatedTimestamp = 0;
    }

    /**
     * @brief MQTT message receiver callback.
     * @param topic Received message topic.
     * @param inFrame Raw message payload bytes.
     * @param length Message payload length.
     * @note Handles Home Assistant online status and custom subscriptions.
     */
    void mqttReceiverCallback(char* topic, byte* inFrame, unsigned int length) {
        String message((char*)inFrame, length);
        String topicName = String(topic);

        log("Message arrived on MQTT topic: " + topicName + ". Message: " + message);

        // Handle Home Assistant online/offline status
        if (topicName == _haOnlineTopic) {
            if (message == "online") {
                mqttHomeAssistantDiscovery();
            }
            return;
        }

        // Dispatch to custom topic subscriptions (thread-safe)
        enterCritical();
        for (auto& sub : _subscriptions) {
            if (sub.topic == topicName && sub.handler != nullptr) {
                sub.handler(message);
            }
        }
        exitCritical();
    }

    /**
     * @brief Process pending MQTT publishes and periodic state updates.
     * @note Publishes queued payloads and device state at configured interval.
     */
    void mqttProcess() {
        if (_device == nullptr) {
            return;
        }

        // Publish all queued messages (thread-safe)
        bool flag = false;
        enterCritical();
        for (const auto& item : _payloads) {
            _mqtt.publish(item.topic.c_str(), item.message.c_str());
            flag = true;
        }
        _payloads.clear();
        exitCritical();

        // Publish device state at configured interval
        unsigned long now = millis();
        if (now - _mqttLastUpdatedTimestamp > _mqttReportPeriod * 1000 || flag) {
            auto stateProvider = _device->getStateProvider();
            if (stateProvider != nullptr) {
                String strPayload = stateProvider();
                _mqtt.publish(_device->getStatusTopic().c_str(), strPayload.c_str());
            }
            _mqttLastUpdatedTimestamp = millis();
        }
    }

    /**
     * @brief Attempt to reconnect to MQTT broker.
     * @note Retries up to 4 times with connection attempts.
     */
    void mqttReconnect() {
        if (_device == nullptr) {
            log("ERROR - Device not initialized, skipping reconnect.");
            return;
        }

        int mqttCounterConn = 0;

        // Retry connection up to 4 times
        while (!_mqtt.connected() && (mqttCounterConn++ < 4) && _mqttServer != "") {
            log("Connecting to MQTT on " + _mqttServer + "...");

            // Attempt MQTT connection with last will message
            if (_mqtt.connect(_device->getDeviceId().c_str(), _mqttUser.c_str(), _mqttPassword.c_str(), _device->getAvailabilityTopic().c_str(), 1, true, "offline")) {
                log("Connected to MQTT on " + _mqttServer);

                // Publish discovery messages for all components
                mqttHomeAssistantDiscovery();

                // Subscribe to Home Assistant online status topic
                _mqtt.subscribe(_haOnlineTopic.c_str());

                // Restore custom subscriptions (thread-safe)
                enterCritical();
                for (auto& sub : _subscriptions) {
                    _mqtt.subscribe(sub.topic.c_str());
                }
                exitCritical();

                // Publish availability message
                _mqtt.publish(_device->getAvailabilityTopic().c_str(), "online", true);
                _mqttLastUpdatedTimestamp = 0;
                _homeAssistantIsConnected = true;
            } else {
                _homeAssistantIsConnected = false;
                log("Connection to MQTT failed, result code = " + String(_mqtt.state()));
            }
        }
    }

} // anonymous namespace

namespace HA {

    void setConnection(String server, int port, String user, String password, int reportPeriod) {
        // Store MQTT connection parameters
        _mqttServer = server;
        _mqttPort = port;
        _mqttUser = user;
        _mqttPassword = password;
        _mqttReportPeriod = reportPeriod;
    }

    void setLogger(LogCallback callback) {
        // Set custom logging callback (nullptr uses Serial)
        _logCallback = callback;
    }

    void initialize(Device* device) {
        // Configure and initialize MQTT client
        _mqtt.setClient(_wifiClient);
        _mqtt.setServer(_mqttServer.c_str(), _mqttPort);
        _mqtt.setCallback(mqttReceiverCallback);
        _mqtt.setBufferSize(4096);
        _mqtt.setKeepAlive(2 * _mqttReportPeriod);

        // Store device pointer for discovery and state publishing
        _device = device;
    }

    void subscribeToTopic(String topic, void (*messageHandler)(String message)) {
        // Add subscription (thread-safe)
        enterCritical();
        _subscriptions.push_back({topic, messageHandler});
        exitCritical();

        // Subscribe immediately if already connected
        if (_mqtt.connected()) {
            _mqtt.subscribe(topic.c_str());
        }
    }

    void sendToTopic(String topic, String message) {
        // Queue message for publishing (thread-safe)
        enterCritical();
        _payloads.push_back({topic, message});
        exitCritical();
    }

    bool loop() {
        // Update connection state
        _homeAssistantIsConnected = _mqtt.connected();

        if (_homeAssistantIsConnected) {
            // Process incoming messages and publish state
            _mqtt.loop();
            mqttProcess();
        } else {
            // Attempt to reconnect
            mqttReconnect();
        }

        return _homeAssistantIsConnected;
    }

} // namespace HA
