#pragma once

#include <vector>

#include "Device.h"
#include "Component.h"
#include "EntityCategory.h"

namespace HA {
    class Device;

    /**
     * @brief Event entity for Home Assistant MQTT Discovery protocol.
     * 
     * Represents an event detection device (e.g., motion sensor, door sensor,
     * button press) that reports events to Home Assistant via MQTT. Supports
     * configurable event types and availability topics.
     * @note Use Event::create() factory method to create instances.
     */
    class Event : public Component {
    public:
        /**
         * @brief Factory method to create a new Event instance.
         * @param uniqueId Unique identifier for the event entity.
         * @param name Human-readable name for the entity.
         * @return Pointer to newly created Event instance.
         * @note Event() constructor is private; use create() factory method only.
         */
        static Event* create(const String& uniqueId, const String& name);

        /**
         * @brief Set the MQTT topic for availability status.
         * @param topic MQTT topic string for availability messages.
         * @return Pointer to this for method chaining.
         */
        Event* setAvailabilityTopic(const String& topic);

        /**
         * @brief Set the MQTT topic for event state messages.
         * @param topic MQTT topic to publish event state changes.
         * @return Pointer to this for method chaining.
         */
        Event* setStateTopic(const String& topic);

        /**
         * @brief Set the list of supported event types.
         * @param eventTypes Vector of event type strings (e.g., "motion", "button_press", "opening").
         * @return Pointer to this for method chaining.
         */
        Event* setEventTypes(const std::vector<String>& eventTypes);

        /**
         * @brief Set a custom icon for the event entity.
         * @param icon Icon string in Home Assistant icon format (e.g., "mdi:camera").
         * @return Pointer to this for method chaining.
         */
        Event* setIcon(const String& icon);

        /**
         * @brief Set the entity category for UI organization.
         * @param category Entity category (None, Diagnostic, or Config).
         * @return Pointer to this for method chaining.
         */
        Event* setEntityCategory(EntityCategory category);

        /**
         * @brief Add this event entity to a Home Assistant device.
         * @param device Pointer to the Device instance to add this component to.
         */
        void addToDevice(Device* device);

        /**
         * @brief Serialize event entity configuration to JSON for MQTT Discovery.
         * @param device Pointer to the parent Device (for default topic resolution).
         * @param obj JsonObject reference to write configuration into.
         */
        void serializeToJson(Device* device, JsonObject obj) override;

    private:
        /**
         * @brief Private constructor - use Event::create() factory method instead.
         */
        Event(const String& uniqueId, const String& name);

        String _availabilityTopic;
        String _stateTopic;
        std::vector<String> _eventTypes;
        String _icon;
        String _entityCategory;
    };
}
