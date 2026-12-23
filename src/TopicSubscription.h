#pragma once

#include <Arduino.h>
#include <vector>

namespace HA {

    /**
     * @brief Topic subscription structure for MQTT subscribe/unsubscribe operations.
     * @note Private to the library - used internally by Component and ESPHomeAssistant.
     */
    struct TopicSubscription {
        String topic;
        void (*handler)(String message);
    };

}
