#pragma once

#include "Component.h"
#include "EntityCategory.h"
#include "DeviceClass.h"
#include "Device.h"

namespace HA {

    class Device;

    /**
     * @brief Represents a Home Assistant sensor entity.
     * @note Supports various device classes and configuration options.
     * @note Use Sensor::create() factory method to create instances.
     */
    class Sensor : public Component {
    public:
        /**
         * @brief Factory method to create a new Sensor instance.
         * @param uniqueId Unique identifier for the sensor.
         * @param name Human-readable sensor name.
         * @return Pointer to the created Sensor.
         * @note Sensor() constructor is private; use create() factory method only.
         */
        static Sensor* create(const String& uniqueId, const String& name);

        /**
         * @brief Set custom state topic.
         * @param topic MQTT topic for sensor state.
         * @return Pointer to this Sensor for chaining.
         */
        Sensor* setStateTopic(const String& topic);

        /**
         * @brief Set custom availability topic.
         * @param topic MQTT topic for availability status.
         * @return Pointer to this Sensor for chaining.
         */
        Sensor* setAvailabilityTopic(const String& topic);

        /**
         * @brief Set value template for state transformation.
         * @param tpl Jinja2 template string.
         * @return Pointer to this Sensor for chaining.
         */
        Sensor* setValueTemplate(const String& tpl);

        /**
         * @brief Set unit of measurement.
         * @param unit Unit string (e.g., "°C", "%", "mmHg").
         * @return Pointer to this Sensor for chaining.
         */
        Sensor* setUnitOfMeasure(const String& unit);

        /**
         * @brief Set device class for sensor type.
         * @param deviceClass Enum value specifying sensor type.
         * @return Pointer to this Sensor for chaining.
         */
        Sensor* setDeviceClass(DeviceClass deviceClass);

        /**
         * @brief Set icon for Home Assistant display.
         * @param icon Icon string (e.g., "mdi:thermometer").
         * @return Pointer to this Sensor for chaining.
         */
        Sensor* setIcon(const String& icon);

        /**
         * @brief Set entity category for grouping.
         * @param category Enum value (e.g., Diagnostic, Config).
         * @return Pointer to this Sensor for chaining.
         */
        Sensor* setEntityCategory(EntityCategory category);

        /**
         * @brief Set suggested display precision.
         * @param precision Number of decimal places (default: -1 = auto).
         * @return Pointer to this Sensor for chaining.
         */
        Sensor* setSuggestedDisplayPrecision(int precision);

        /**
         * @brief Add this sensor to a device.
         * @param device Pointer to the Device to add this sensor to.
         */
        void addToDevice(Device* device);

        /**
         * @brief Serialize sensor configuration to JSON.
         * @param device Pointer to the parent Device.
         * @param obj JsonObject to write sensor config to.
         */
        void serializeToJson(Device* device, JsonObject obj) override;

    private:
        /**
         * @brief Private constructor - use Sensor::create() factory method instead.
         */
        Sensor(const String& uniqueId, const String& name);

        String _stateTopic;                   // MQTT state topic
        String _availabilityTopic;            // MQTT availability topic
        String _valueTemplate;                // Jinja2 value template
        String _unitOfMeasure;                // Unit of measurement
        String _deviceClass;                  // Device class string
        String _icon;                         // Icon string
        String _entityCategory;               // Entity category string
        int _suggestedDisplayPrecision = -1;  // Display decimal places (-1 = auto)

        friend class Device;
    };

}
