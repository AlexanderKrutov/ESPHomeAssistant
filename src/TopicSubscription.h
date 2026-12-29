#pragma once

#include <Arduino.h>
#include <functional>
#include <vector>

namespace HA {

    /**
     * @brief Topic subscription structure for MQTT subscribe/unsubscribe operations.
     * @note Private to the library - used internally by Component and ESPHomeAssistant.
     */
    struct TopicSubscription {
        String topic;
        std::function<void(String)> handler;
    };

}
