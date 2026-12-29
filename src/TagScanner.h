#pragma once

#include <functional>

#include "Component.h"
#include "Device.h"

namespace HA {

    class Device;

    /**
     * @brief Tag Scanner entity for Home Assistant MQTT Discovery protocol.
     *
     * Represents a RFID/NFC tag scanner that reports scanned tag IDs to Home Assistant.
     * Uses MQTT message payload to generate tag scanned events.
     * @see https://www.home-assistant.io/integrations/tag.mqtt/
     * @note Use TagScanner::create() factory method to create instances.
     */
    class TagScanner : public Component {
    public:
        /**
         * @brief Factory method to create a new TagScanner instance.
         * @param uniqueId Unique identifier for the tag scanner.
         * @param name Human-readable tag scanner name.
         * @return Pointer to the created TagScanner.
         * @note TagScanner() constructor is private; use create() factory method only.
         */
        static TagScanner* create(const String& uniqueId, const String& name);

        /**
         * @brief Set the MQTT message publisher callback.
         * @param publisher Function that publishes messages to MQTT topics.
         * @return Pointer to this TagScanner for method chaining.
         */
        TagScanner* setPublisher(std::function<void(String)>& publisher);

        /**
         * @brief Set value template for tag ID extraction.
         * @param tpl Jinja2 template string that returns a tag ID.
         * @return Pointer to this TagScanner for method chaining.
         */
        TagScanner* setValueTemplate(const String& tpl);

        /**
         * @brief Add this tag scanner to a device.
         * @param device Pointer to the Device to add this tag scanner to.
         */
        void addToDevice(Device* device);

        /**
         * @brief Serialize tag scanner configuration to JSON.
         * @param device Pointer to the parent Device.
         * @param obj JsonObject to write tag scanner config to.
         */
        void serializeToJson(Device* device, JsonObject obj) override;

    private:
        /**
         * @brief Private constructor - use TagScanner::create() factory method instead.
         */
        TagScanner(const String& uniqueId, const String& name);

        String _tagsTopic;          // MQTT topic for tag scanned events (required)
        String _valueTemplate;      // Jinja2 value template for tag ID extraction

        friend class Device;
    };

}
