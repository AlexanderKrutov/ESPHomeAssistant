#pragma once

#include <vector>

#include "Component.h"
#include "Device.h"
#include "EntityCategory.h"

namespace HA {

    class Device;

    /**
     * @brief Siren entity for Home Assistant MQTT Discovery protocol.
     *
     * Represents a siren (alarm, bell, notification device) discoverable and
     * controllable via Home Assistant. Supports state/command topics,
     * payload customization, optimistic mode, tones, duration, and volume control.
     * @note Use Siren::create() factory method to create instances.
     */
    class Siren : public Component {
    public:
        /**
         * @brief Factory method to create a new Siren instance.
         * @param uniqueId Unique identifier for the siren entity.
         * @param name Human-readable name for the entity.
         * @return Pointer to the created Siren.
         * @note Siren() constructor is private; use create() factory method only.
         */
        static Siren* create(const String& uniqueId, const String& name);

        /**
         * @brief Set value template for state transformation.
         * @param templateStr Jinja2 template string.
         * @return Pointer to this Siren for method chaining.
         */
        Siren* setValueTemplate(const String& templateStr);

        /**
         * @brief Set the callback handler for siren state commands.
         * @param handler Callback function invoked when a message is received on the command topic.
         * @return Pointer to this Siren for method chaining.
         */
        Siren* setCommandHandler(std::function<void(String)> handler);

        /**
         * @brief Set the payload value for turning the siren on.
         * @param payload Payload string for ON state (default "ON").
         * @return Pointer to this Siren for method chaining.
         */
        Siren* setPayloadOn(const String& payload);

        /**
         * @brief Set the payload value for turning the siren off.
         * @param payload Payload string for OFF state (default "OFF").
         * @return Pointer to this Siren for method chaining.
         */
        Siren* setPayloadOff(const String& payload);

        /**
         * @brief Set the payload string representing the ON state in state topic messages.
         * @param payload Payload string for ON state in state topic (default same as setPayloadOn).
         * @return Pointer to this Siren for method chaining.
         */
        Siren* setStateOn(const String& payload);

        /**
         * @brief Set the payload string representing the OFF state in state topic messages.
         * @param payload Payload string for OFF state in state topic (default same as setPayloadOff).
         * @return Pointer to this Siren for method chaining.
         */
        Siren* setStateOff(const String& payload);

        /**
         * @brief Set list of available tones for the siren.
         * @param tones Vector of tone name strings.
         * @return Pointer to this Siren for method chaining.
         */
        Siren* setAvailableTones(const std::vector<String>& tones);

        /**
         * @brief Set whether the siren supports duration parameter.
         * @param support True to support duration, false to disable.
         * @return Pointer to this Siren for method chaining.
         */
        Siren* setSupportDuration(bool support);

        /**
         * @brief Set whether the siren supports volume control.
         * @param support True to support volume control, false to disable.
         * @return Pointer to this Siren for method chaining.
         */
        Siren* setSupportVolumeSet(bool support);

        /**
         * @brief Set icon for Home Assistant display.
         * @param icon Icon string (e.g., "mdi:alarm").
         * @return Pointer to this Siren for method chaining.
         */
        Siren* setIcon(const String& icon);

        /**
         * @brief Set entity category for grouping.
         * @param category Enum value (e.g., Diagnostic, Config).
         * @return Pointer to this Siren for method chaining.
         */
        Siren* setEntityCategory(EntityCategory category);

        /**
         * @brief Set whether the siren is enabled by default in Home Assistant.
         * @param enabled True to enable by default, false to disable.
         * @return Pointer to this Siren for method chaining.
         */
        Siren* setEnabledByDefault(bool enabled);

        /**
         * @brief Set whether the siren is visible by default in Home Assistant.
         * @param visible True to show by default, false to hide.
         * @return Pointer to this Siren for method chaining.
         */
        Siren* setVisibleByDefault(bool visible);

        /**
         * @brief Add this siren to a device.
         * @param device Pointer to the Device to add this siren to.
         */
        void addToDevice(Device* device);

        /**
         * @brief Serialize siren configuration to JSON.
         * @param device Pointer to the parent Device.
         * @param obj JsonObject to write siren config to.
         */
        void serializeToJson(Device* device, JsonObject obj) override;

    private:
        Siren(const String& uniqueId, const String& name);

        String _valueTemplate;
        String _commandTopic;
        String _stateTopic;

        String _payloadOn = "ON";
        String _payloadOff = "OFF";
        String _stateOn;
        String _stateOff;

        std::vector<String> _availableTones;

        bool _supportDuration = true;
        bool _supportVolumeSet = true;

        String _icon;
        String _entityCategory;

        bool _enabledByDefault = true;
        bool _visibleByDefault = true;

        friend class Device;
    };

}
