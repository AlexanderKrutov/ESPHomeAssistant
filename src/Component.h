#pragma once

#include <ArduinoJson.h>
#include "Device.h"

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
    
    protected:
        String _type;           // Component type (e.g., "sensor", "binary_sensor")
        String _uniqueId;       // Unique identifier for Home Assistant
        String _name;           // Human-readable name

        /**
         * @brief Serialize base properties to JSON object.
         * @param obj JsonObject to write base properties to.
         */
        void serializeBaseToJson(JsonObject obj) const;

    private:
        // Pure virtual method for component-specific serialization
        virtual void serializeToJson(Device* device, JsonObject obj) = 0;

        friend class Device;
    };

}
