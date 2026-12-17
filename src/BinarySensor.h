#pragma once

#include "Component.h"
#include "EntityCategory.h"
#include "DeviceClass.h"
#include "Device.h"

namespace HA {

    class Device;

    /**
     * @brief Represents a Home Assistant binary sensor entity.
     * @note Binary sensors have two states: on/off.
     * @note Use BinarySensor::create() factory method to create instances.
     */
    class BinarySensor : public Component {
    public:
        /**
         * @brief Factory method to create a new BinarySensor instance.
         * @param uniqueId Unique identifier for the binary sensor.
         * @param name Human-readable binary sensor name.
         * @return Pointer to the created BinarySensor.
         * @note BinarySensor() constructor is private; use create() factory method only.
         */
        static BinarySensor* create(const String& uniqueId, const String& name);

        /**
         * @brief Set custom availability topic.
         * @param topic MQTT topic for availability status.
         * @return Pointer to this BinarySensor for chaining.
         */
        BinarySensor* setAvailabilityTopic(const String& topic);

        /**
         * @brief Set custom state topic.
         * @param topic MQTT topic for sensor state.
         * @return Pointer to this BinarySensor for chaining.
         */
        BinarySensor* setStateTopic(const String& topic);

        /**
         * @brief Set value template for state transformation.
         * @param tpl Jinja2 template string.
         * @return Pointer to this BinarySensor for chaining.
         */
        BinarySensor* setValueTemplate(const String& tpl);

        /**
         * @brief Set device class for sensor type.
         * @param deviceClass Enum value specifying sensor type.
         * @return Pointer to this BinarySensor for chaining.
         */
        BinarySensor* setDeviceClass(DeviceClass deviceClass);

        /**
         * @brief Set icon for Home Assistant display.
         * @param icon Icon string (e.g., "mdi:signal").
         * @return Pointer to this BinarySensor for chaining.
         */
        BinarySensor* setIcon(const String& icon);

        /**
         * @brief Set entity category for grouping.
         * @param category Enum value (e.g., Diagnostic, Config).
         * @return Pointer to this BinarySensor for chaining.
         */
        BinarySensor* setEntityCategory(EntityCategory category);

        /**
         * @brief Add this binary sensor to a device.
         * @param device Pointer to the Device to add this binary sensor to.
         */
        void addToDevice(Device* device);

        /**
         * @brief Serialize binary sensor configuration to JSON.
         * @param device Pointer to the parent Device.
         * @param obj JsonObject to write binary sensor config to.
         */
        void serializeToJson(Device* device, JsonObject obj) override;

    private:
        /**
         * @brief Private constructor - use BinarySensor::create() factory method instead.
         */
        BinarySensor(const String& uniqueId, const String& name);

        String _availabilityTopic;    // MQTT availability topic
        String _stateTopic;           // MQTT state topic
        String _valueTemplate;        // Jinja2 value template
        String _deviceClass;          // Device class string
        String _icon;                 // Icon string
        String _entityCategory;       // Entity category string

        friend class Device;
    };

}
