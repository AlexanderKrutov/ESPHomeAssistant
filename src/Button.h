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
     * @note Use Button::create() factory method to create instances.
     */
    class Button : public Component {
    public:
        /**
         * @brief Factory method to create a new Button instance.
         * @param uniqueId Unique identifier for the button entity.
         * @param name Human-readable name for the entity.
         * @return Pointer to the created Button.
         * @note Button() constructor is private; use create() factory method only.
         */
        static Button* create(const String& uniqueId, const String& name);

        /**
         * @brief Set the callback handler for button press commands.
         * @param handler Callback function invoked when a message is received on the command topic.
         * @return Pointer to this Button for method chaining.
         */
        Button* setCommandHandler(std::function<void(String)> handler);

        /**
         * @brief Set the payload value sent when the button is pressed.
         * @param payload Payload string sent on button press (default "PRESS").
         * @return Pointer to this Button for method chaining.
         */
        Button* setPayloadPress(const String& payload);

        /**
         * @brief Set the device class for the button.
         * @param deviceClass Device class string (e.g., "restart", "reboot").
         * @return Pointer to this Button for method chaining.
         */
        Button* setDeviceClass(const String& deviceClass);

        /**
         * @brief Set icon for Home Assistant display.
         * @param icon Icon string (e.g., "mdi:restart").
         * @return Pointer to this Button for method chaining.
         */
        Button* setIcon(const String& icon);

        /**
         * @brief Set entity category for grouping.
         * @param category Enum value (e.g., Diagnostic, Config).
         * @return Pointer to this Button for method chaining.
         */
        Button* setEntityCategory(EntityCategory category);

        /**
         * @brief Set whether the button is enabled by default in Home Assistant.
         * @param enabled True to enable by default, false to disable.
         * @return Pointer to this Button for method chaining.
         */
        Button* setEnabledByDefault(bool enabled);

        /**
         * @brief Set whether the button is visible by default in Home Assistant.
         * @param visible True to show by default, false to hide.
         * @return Pointer to this Button for method chaining.
         */
        Button* setVisibleByDefault(bool visible);

        /**
         * @brief Add this button to a device.
         * @param device Pointer to the Device to add this button to.
         */
        void addToDevice(Device* device);

        /**
         * @brief Serialize button configuration to JSON.
         * @param device Pointer to the parent Device.
         * @param obj JsonObject to write button config to.
         */
        void serializeToJson(Device* device, JsonObject obj) override;

    private:
        Button(const String& uniqueId, const String& name);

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