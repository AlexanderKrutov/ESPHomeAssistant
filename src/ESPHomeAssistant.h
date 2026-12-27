#pragma once

#include <Arduino.h>

#include "Device.h"
#include "Component.h"
#include "Sensor.h"
#include "BinarySensor.h"
#include "Button.h"
#include "Climate.h"
#include "AlarmControlPanel.h"
#include "Switch.h"
#include "Event.h"
#include "TagScanner.h"
#include "EntityCategory.h"
#include "DeviceClass.h"
#include "TopicSubscription.h"

namespace HA {

    /**
     * @brief Callback type for custom logging.
     * @param message Log message string.
     */
    using LogCallback = void (*)(String message);

    /**
     * @brief Set MQTT connection parameters.
     * @param server MQTT broker IP address or hostname.
     * @param port MQTT broker port (default: 1883).
     * @param user MQTT username.
     * @param password MQTT password.
     * @param reportPeriod State report interval in seconds.
     */
    void setConnection(String server, int port, String user, String password, int reportPeriod);

    /**
     * @brief Set a custom logging callback function.
     * @param callback Function pointer for logging, or nullptr to use Serial.
     * @note If callback is nullptr, messages are logged to Serial.
     */
    void setLogger(LogCallback callback);

    /**
     * @brief Initialize the Home Assistant integration.
     * @param device Pointer to the Device object to register.
     * @note Must be called after configuring connection and adding components.
     */
    void initialize(Device* device);

    /**
     * @brief Send a message to an MQTT topic.
     * @param topic MQTT topic to publish to.
     * @param message Message payload to send.
     */
    void sendToTopic(String topic, String message);

    /**
     * @brief Main loop function - call periodically from your task loop.
     * @return true if connected to MQTT broker, false otherwise.
     * @note Handles MQTT reconnection, state publishing, and message processing.
     */
    bool loop();

    /**
     * @brief Clean up resources (mutexes, subscriptions, payloads).
     * @note Call this when the library is no longer needed to free allocated resources.
     *       This prevents memory leaks on watchdog resets or re-initialization.
     */
    void cleanup();

}
