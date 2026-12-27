#pragma once

#include "Component.h"
#include "Device.h"
#include "EntityCategory.h"

namespace HA {

    class Device;

    /**
     * @brief Button entity for Home Assistant MQTT Discovery protocol.
     *
     * Represents a stateless button (reboot, restart, trigger, etc.).
     * When pressed in Home Assistant, the configured command topic is published
     * with payload_press.
     *
     * @note Use Button::create() factory method to create instances.
     */
    class Button : public Component {
    public:
        static Button* create(const String& uniqueId, const String& name);

        Button* setAvailabilityTopic(const String& topic);
        Button* setAvailabilityTemplate(const String& templateStr);

        Button* setCommandTopic(const String& topic, void (*handler)(String message) = nullptr);

        Button* setPayloadPress(const String& payload);

        Button* setDeviceClass(const String& deviceClass);
        Button* setIcon(const String& icon);
        Button* setEntityCategory(EntityCategory category);

        Button* setEnabledByDefault(bool enabled);
        Button* setVisibleByDefault(bool visible);

        void addToDevice(Device* device);
        void serializeToJson(Device* device, JsonObject obj) override;

    private:
        Button(const String& uniqueId, const String& name);

        String _availabilityTopic;
        String _availabilityTemplate;

        String _commandTopic;
        String _payloadPress = "PRESS";

        String _deviceClass;
        String _icon;
        String _entityCategory;

        bool _enabledByDefault = true;
        bool _visibleByDefault = true;

        friend class Device;
    };

}