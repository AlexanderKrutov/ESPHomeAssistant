#pragma once

#include <ArduinoJson.h>
#include <vector>

#include "Device.h"
#include "TopicSubscription.h"

namespace HA {

    class Device;

    /**
     * @brief Base class for all Home Assistant entities (Sensor, BinarySensor, Event, etc.).
     * @note Uses abstract virtual method serializeToJson() for polymorphic serialization.
     */
    class Component {
    public:
        /**
         * @brief Create a new Component.
         * @param type Component type (e.g., "sensor", "binary_sensor", "event").
         * @param uniqueId Unique identifier for the component.
         * @param name Human-readable component name.
         */
        Component(const String& type, const String& uniqueId, const String& name);
        
        virtual ~Component() = default;

        /**
         * @brief Get the unique identifier.
         * @return Reference to the unique ID string.
         */
        const String& getUniqueId() const { return _uniqueId; }

        /**
         * @brief Add this component to a device.
         * @param device Pointer to the Device to add this component to.
         */
        void addToDevice(Device* device);

        /**
         * @brief Get the device that owns this component.
         * @return Pointer to the owning Device, or nullptr if not owned.
         */
        Device* getOwner() const { return _owner; }

        /**
         * @brief Reset the owner pointer to nullptr.
         * @note Used during library cleanup to allow re-initialization.
         */
        void resetOwner() { _owner = nullptr; }

        /**
         * @brief Register a command topic subscription for this component.
         * @param topic MQTT topic to subscribe to.
         * @param handler Callback function invoked when a message is received.
         * @return Pointer to this for method chaining.
         * @note Subscriptions are collected during initialization and registered with MQTT.
         */
        void setCommandTopic(const String& topic, void (*handler)(String message));

        /**
         * @brief Get registered command topic subscriptions.
         * @return Vector of topic subscription structures.
         */
        const std::vector<TopicSubscription>& getCommandSubscriptions() const { return _commandSubscriptions; }

    protected:
        String _type;           // Component type (e.g., "sensor", "binary_sensor")
        String _uniqueId;       // Unique identifier for Home Assistant
        String _name;           // Human-readable name
        Device* _owner = nullptr;  // Device that owns this component

        /**
         * @brief Serialize base properties to JSON object.
         * @param obj JsonObject to write base properties to.
         */
        void serializeBaseToJson(JsonObject obj) const;

    private:
        // Pure virtual method for component-specific serialization
        virtual void serializeToJson(Device* device, JsonObject obj) = 0;

        std::vector<TopicSubscription> _commandSubscriptions;

        friend class Device;
    };

}
