#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <functional>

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

    bool                _initialized = false;
    String              _deviceId;
    String              _discoveryTopic;
    String              _availabilityTopic;
    String              _statusTopic;
    String              _discoveryPayload;
    std::function<String()> _stateProvider;
    HA::Device*         _currentDevice = nullptr;

    HA::LogCallback _logCallback = nullptr;

    // Topic payload
    struct TopicPayload {
        String topic;
        String message;
    };

    // Topic subscriptions and pending payloads (protected by mutex)
    std::vector<HA::TopicSubscription> _subscriptions;
    std::vector<TopicPayload> _payloads;

    // Thread-safe access to subscriptions and payloads
    SemaphoreHandle_t _payloadMutex = nullptr;
    SemaphoreHandle_t _subscriptionMutex = nullptr;
    SemaphoreHandle_t _mqttMutex = nullptr;
    bool _mutexesCreated = false;

    void ensureMutexes() {
        if (_mutexesCreated) return;
        if (_payloadMutex == nullptr)      _payloadMutex      = xSemaphoreCreateMutex();
        if (_subscriptionMutex == nullptr) _subscriptionMutex = xSemaphoreCreateMutex();
        if (_mqttMutex == nullptr)         _mqttMutex         = xSemaphoreCreateRecursiveMutex();
        _mutexesCreated = true;
    }

    void cleanupMutexes() {
        if (_payloadMutex != nullptr) {
            vSemaphoreDelete(_payloadMutex);
            _payloadMutex = nullptr;
        }
        if (_subscriptionMutex != nullptr) {
            vSemaphoreDelete(_subscriptionMutex);
            _subscriptionMutex = nullptr;
        }
        if (_mqttMutex != nullptr) {
            vSemaphoreDelete(_mqttMutex);
            _mqttMutex = nullptr;
        }
        _mutexesCreated = false;
    }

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
        if (!_initialized) {
            log("ERROR - Device not initialized, skipping discovery.");
            return;
        }

        if (xSemaphoreTakeRecursive(_mqttMutex, pdMS_TO_TICKS(100)) == pdTRUE) {
            if (_mqtt.connected()) {
                _mqtt.publish(_discoveryTopic.c_str(), _discoveryPayload.c_str(), true);
                _mqtt.publish(_availabilityTopic.c_str(), "online", true);
                log("Home Assistant discovery message has been sent.");
                _mqttLastUpdatedTimestamp = 0;
            } else {
                _homeAssistantIsConnected = false;
            }
            xSemaphoreGiveRecursive(_mqttMutex);
        }
    }

    /**
     * @brief MQTT message receiver callback.
     * @param topic Received message topic.
     * @param inFrame Raw message payload bytes.
     * @param length Message payload length.
     * @note Handles Home Assistant online status and custom subscriptions.
     */
    void mqttReceiverCallback(char* topic, byte* inFrame, unsigned int length) {
        // Ensure mutexes are created before using them
        ensureMutexes();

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

        std::vector<HA::TopicSubscription> localSubs;
        if (xSemaphoreTake(_subscriptionMutex, pdMS_TO_TICKS(10)) == pdTRUE) {
            for (const auto& sub : _subscriptions) {
                if (sub.topic == topicName) {
                    localSubs.push_back(sub);
                }
            }
            xSemaphoreGive(_subscriptionMutex);
        }

        bool flag = false;

        for (const auto& sub : localSubs) {
            if (sub.handler != nullptr) {
                sub.handler(message);
                flag = true;
            }
        }

        // need to update state
        if (flag && _stateProvider) {
            if (xSemaphoreTakeRecursive(_mqttMutex, pdMS_TO_TICKS(100)) == pdTRUE) {
                String strPayload = _stateProvider();
                _mqtt.publish(_statusTopic.c_str(), strPayload.c_str());
                _mqttLastUpdatedTimestamp = millis();
                xSemaphoreGiveRecursive(_mqttMutex);
            }
        }
    }

    /**
     * @brief Process pending MQTT publishes and periodic state updates.
     * @note Publishes queued payloads and device state at configured interval.
     */
    void mqttProcess() {
        if (!_initialized) {
            return;
        }

        std::vector<TopicPayload> localPayloads;
        if (xSemaphoreTake(_payloadMutex, pdMS_TO_TICKS(10)) == pdTRUE) {
            localPayloads.swap(_payloads);
            xSemaphoreGive(_payloadMutex);
        }

        bool flag = !localPayloads.empty();

        if (xSemaphoreTakeRecursive(_mqttMutex, pdMS_TO_TICKS(100)) == pdTRUE) {
            for (const auto& item : localPayloads) {
                _mqtt.publish(item.topic.c_str(), item.message.c_str());
            }

            unsigned long now = millis();
            if (now - _mqttLastUpdatedTimestamp > _mqttReportPeriod * 1000 || flag) {
                if (_stateProvider) {
                    String strPayload = _stateProvider();
                    _mqtt.publish(_statusTopic.c_str(), strPayload.c_str());
                }
                _mqttLastUpdatedTimestamp = millis();
            }
            xSemaphoreGiveRecursive(_mqttMutex);
        }
    }

    /**
     * @brief Attempt to reconnect to MQTT broker.
     * @note Retries up to 4 times with connection attempts.
     */
    void mqttReconnect() {
        if (!_initialized) {
            log("ERROR - Device not initialized, skipping reconnect.");
            return;
        }

        int mqttCounterConn = 0;

        while (mqttCounterConn++ < 4 && _mqttServer != "") {
            if (xSemaphoreTakeRecursive(_mqttMutex, pdMS_TO_TICKS(100)) != pdTRUE) {
                return;
            }

            bool connected = _mqtt.connected();
            if (!connected) {
                log("Connecting to MQTT on " + _mqttServer + "...");
                connected = _mqtt.connect(
                    _deviceId.c_str(),
                    _mqttUser.c_str(),
                    _mqttPassword.c_str(),
                    _availabilityTopic.c_str(),
                    1, true, "offline"
                );
                if (!connected) {
                    _homeAssistantIsConnected = false;
                    log("Connection to MQTT failed, result code = " + String(_mqtt.state()));
                }
            }
            xSemaphoreGiveRecursive(_mqttMutex);

            if (connected) {
                log("Connected to MQTT on " + _mqttServer);

                mqttHomeAssistantDiscovery();

                std::vector<HA::TopicSubscription> localSubs;
                if (xSemaphoreTake(_subscriptionMutex, pdMS_TO_TICKS(10)) == pdTRUE) {
                    localSubs = _subscriptions;
                    xSemaphoreGive(_subscriptionMutex);
                }

                if (xSemaphoreTakeRecursive(_mqttMutex, pdMS_TO_TICKS(100)) == pdTRUE) {
                    _mqtt.subscribe(_haOnlineTopic.c_str());
                    for (const auto& sub : localSubs) {
                        _mqtt.subscribe(sub.topic.c_str());
                    }
                    _mqtt.publish(_availabilityTopic.c_str(), "online", true);
                    _mqttLastUpdatedTimestamp = 0;
                    _homeAssistantIsConnected = true;
                    xSemaphoreGiveRecursive(_mqttMutex);
                }
                return;
            }
        }
    }

} // anonymous namespace

namespace HA {

    void setConnection(String server, int port, String user, String password, int reportPeriod) {
        _mqttServer = server;
        _mqttPort = port;
        _mqttUser = user;
        _mqttPassword = password;
        _mqttReportPeriod = reportPeriod;
    }

    void setLogger(LogCallback callback) {
        _logCallback = callback;
    }

    void initialize(Device* device) {
        ensureMutexes();

        if (device != nullptr) {
            _deviceId          = device->getDeviceId();
            _discoveryTopic    = device->getDiscoveryTopic();
            _availabilityTopic = device->getAvailabilityTopic();
            _statusTopic       = device->getStatusTopic();
            _discoveryPayload  = device->serializeToJson();
            _stateProvider     = device->getStateProvider();
            _currentDevice     = device;

            // Collect command topic subscriptions from all components
            for (auto* comp : device->getComponents()) {
                auto subscriptions = comp->getCommandSubscriptions();
                for (const auto& sub : subscriptions) {
                    _subscriptions.push_back(sub);
                }
            }
        } else {
            _deviceId          = "";
            _discoveryTopic    = "";
            _availabilityTopic = "";
            _statusTopic       = "";
            _discoveryPayload  = "";
            _stateProvider     = nullptr;
            _currentDevice     = nullptr;
        }

        _mqtt.setClient(_wifiClient);
        _mqtt.setServer(_mqttServer.c_str(), _mqttPort);
        _mqtt.setCallback(mqttReceiverCallback);
        _mqtt.setBufferSize(_discoveryPayload.length() + 256);
        _mqtt.setKeepAlive(2 * _mqttReportPeriod);

        _initialized = (device != nullptr);
    }

        /**
     * @brief Internal function to queue a message for publishing to an MQTT topic.
     * @param topic MQTT topic to publish to.
     * @param message Message payload to send.
     */
    void sendToTopic(String topic, String message) {
        ensureMutexes();

        if (xSemaphoreTake(_payloadMutex, pdMS_TO_TICKS(10)) == pdTRUE) {
            _payloads.push_back({topic, message});
            xSemaphoreGive(_payloadMutex);
        }
    }

    bool loop() {
        ensureMutexes();

        bool connected;
        if (xSemaphoreTakeRecursive(_mqttMutex, pdMS_TO_TICKS(100)) == pdTRUE) {
            connected = _mqtt.connected();
            if (connected) {
                _mqtt.loop();
            }
            xSemaphoreGiveRecursive(_mqttMutex);
        } else {
            connected = false;
        }

        _homeAssistantIsConnected = connected;

        if (connected) {
            mqttProcess();
        } else {
            mqttReconnect();
        }

        return _homeAssistantIsConnected;
    }

    void cleanup() {
        // Reset owner pointers on all components to allow re-initialization
        if (_currentDevice != nullptr) {
            for (auto* comp : _currentDevice->getComponents()) {
                comp->resetOwner();
            }
        }

        // Unsubscribe from all topics
        std::vector<HA::TopicSubscription> localSubs;
        if (xSemaphoreTake(_subscriptionMutex, pdMS_TO_TICKS(10)) == pdTRUE) {
            localSubs = _subscriptions;
            _subscriptions.clear();
            xSemaphoreGive(_subscriptionMutex);
        }

        // Disconnect MQTT
        if (xSemaphoreTakeRecursive(_mqttMutex, pdMS_TO_TICKS(100)) == pdTRUE) {
            if (_mqtt.connected()) {
                _mqtt.publish(_availabilityTopic.c_str(), "offline", true);
                _mqtt.disconnect();
            }
            xSemaphoreGiveRecursive(_mqttMutex);
        }

        // Clear all state
        _initialized = false;
        _homeAssistantIsConnected = false;
        _payloads.clear();
        _subscriptions.clear();
        _deviceId = "";
        _discoveryTopic = "";
        _availabilityTopic = "";
        _statusTopic = "";
        _discoveryPayload = "";
        _stateProvider = nullptr;
        _currentDevice = nullptr;

        // Delete mutexes to free memory
        cleanupMutexes();
    }

} // namespace HA
