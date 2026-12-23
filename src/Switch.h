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
        static Switch* create(const String& uniqueId, const String& name);

        Switch* setAvailabilityTopic(const String& topic);
        Switch* setAvailabilityTemplate(const String& templateStr);

        Switch* setStateTopic(const String& topic);
        Switch* setValueTemplate(const String& templateStr);

        Switch* setCommandTopic(const String& topic, void (*handler)(String message) = nullptr);

        Switch* setPayloadOn(const String& payload);
        Switch* setPayloadOff(const String& payload);

        Switch* setStateOn(const String& payload);
        Switch* setStateOff(const String& payload);

        Switch* setIcon(const String& icon);
        Switch* setEntityCategory(EntityCategory category);

        void addToDevice(Device* device);
        void serializeToJson(Device* device, JsonObject obj) override;

    private:
        Switch(const String& uniqueId, const String& name);

        String _availabilityTopic;
        String _availabilityTemplate;

        String _stateTopic;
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