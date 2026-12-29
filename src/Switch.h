#pragma once

#include "Component.h"
#include "Device.h"
#include "EntityCategory.h"

namespace HA {

    class Device;

    /**
     * @brief Switch entity for Home Assistant MQTT Discovery protocol.
     *
     * Represents a binary switch (relay, light, outlet) discoverable and
     * controllable via Home Assistant. Supports state/command topics,
     * payload customization, optimistic mode, and availability.
     * @note Use Switch::create() factory method to create instances.
     */
    class Switch : public Component {
    public:
        /**
         * @brief Factory method to create a new Switch instance.
         * @param uniqueId Unique identifier for the switch entity.
         * @param name Human-readable name for the entity.
         * @return Pointer to the created Switch.
         * @note Switch() constructor is private; use create() factory method only.
         */
        static Switch* create(const String& uniqueId, const String& name);



        /**
         * @brief Set value template for state transformation.
         * @param templateStr Jinja2 template string.
         * @return Pointer to this Switch for method chaining.
         */
        Switch* setValueTemplate(const String& templateStr);

        /**
         * @brief Set the callback handler for switch commands.
         * @param handler Callback function invoked when a message is received on the command topic.
         * @return Pointer to this Switch for method chaining.
         */
        Switch* setCommandHandler(std::function<void(String)> handler);

        /**
         * @brief Set the payload value for turning the switch on.
         * @param payload Payload string for ON state (default "ON").
         * @return Pointer to this Switch for method chaining.
         */
        Switch* setPayloadOn(const String& payload);

        /**
         * @brief Set the payload value for turning the switch off.
         * @param payload Payload string for OFF state (default "OFF").
         * @return Pointer to this Switch for method chaining.
         */
        Switch* setPayloadOff(const String& payload);

        /**
         * @brief Set the payload string representing the ON state in state topic messages.
         * @param payload Payload string for ON state in state topic (default same as setPayloadOn).
         * @return Pointer to this Switch for method chaining.
         */
        Switch* setStateOn(const String& payload);

        /**
         * @brief Set the payload string representing the OFF state in state topic messages.
         * @param payload Payload string for OFF state in state topic (default same as setPayloadOff).
         * @return Pointer to this Switch for method chaining.
         */
        Switch* setStateOff(const String& payload);

        /**
         * @brief Set icon for Home Assistant display.
         * @param icon Icon string (e.g., "mdi:power").
         * @return Pointer to this Switch for method chaining.
         */
        Switch* setIcon(const String& icon);

        /**
         * @brief Set entity category for grouping.
         * @param category Enum value (e.g., Diagnostic, Config).
         * @return Pointer to this Switch for method chaining.
         */
        Switch* setEntityCategory(EntityCategory category);

        /**
         * @brief Add this switch to a device.
         * @param device Pointer to the Device to add this switch to.
         */
        void addToDevice(Device* device);

        /**
         * @brief Serialize switch configuration to JSON.
         * @param device Pointer to the parent Device.
         * @param obj JsonObject to write switch config to.
         */
        void serializeToJson(Device* device, JsonObject obj) override;

    private:
        Switch(const String& uniqueId, const String& name);

        String _valueTemplate;
        String _commandTopic;

        String _payloadOn = "ON";
        String _payloadOff = "OFF";

        String _stateOn;
        String _stateOff;
        String _icon;
        String _entityCategory;

        friend class Device;
    };
}