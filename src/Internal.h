#pragma once

#include <Arduino.h>

namespace HA {
    /**
     * @brief Internal function to queue a message for publishing to an MQTT topic.
     * @param topic MQTT topic to publish to.
     * @param message Message payload to send.
     */
    void sendToTopic(String topic, String message);
}