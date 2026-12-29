#pragma once

#include <vector>

#include "Component.h"
#include "Device.h"

namespace HA {

    class Device;

    /**
     * @brief Climate entity for Home Assistant MQTT Discovery protocol.
     * 
     * Represents a climate control device (e.g., HVAC, thermostat) that can be
     * discovered and controlled via Home Assistant. Supports temperature settings,
     * mode configuration, and availability topics.
     * @note Use Climate::create() factory method to create instances.
     */
    class Climate : public Component {
    public:
        /**
         * @brief Factory method to create a new Climate instance.
         * @param uniqueId Unique identifier for the climate entity.
         * @param name Human-readable name for the entity.
         * @return Pointer to the created Climate.
         * @note Climate() constructor is private; use create() factory method only.
         */
        static Climate* create(const String& uniqueId, const String& name);

        /**
         * @brief Set minimum temperature for the climate entity.
         * @param temp Minimum temperature value (integer).
         * @return Pointer to this Climate for method chaining.
         */
        Climate* setMinTemp(int temp);

        /**
         * @brief Set maximum temperature for the climate entity.
         * @param temp Maximum temperature value (integer).
         * @return Pointer to this Climate for method chaining.
         */
        Climate* setMaxTemp(int temp);

        /**
         * @brief Set temperature adjustment step size.
         * @param step Temperature step value (e.g., 0.5 for half-degree increments).
         * @return Pointer to this Climate for method chaining.
         */
        Climate* setTempStep(float step);

        /**
         * @brief Set temperature unit for the climate entity.
         * @param unit Temperature unit string (e.g., "C" for Celsius, "F" for Fahrenheit).
         * @return Pointer to this Climate for method chaining.
         */
        Climate* setTempUnit(const String& unit);

        /**
         * @brief Set the template for current temperature state.
         * @param templateStr JSON template to extract temperature value from payload.
         * @return Pointer to this Climate for method chaining.
         */
        Climate* setCurrentTemperatureTemplate(const String& templateStr);

        /**
         * @brief Set the template for target temperature state.
         * @param templateStr Optional JSON template to extract target temperature value.
         * @return Pointer to this Climate for method chaining.
         */
        Climate* setTargetTemperatureTemplate(const String& templateStr);

        /**
         * @brief Set the template for climate mode state.
         * @param templateStr Optional JSON template to extract mode value from payload.
         * @return Pointer to this Climate for method chaining.
         */
        Climate* setModeStateTemplate(const String& templateStr);

        /**
         * @brief Set the callback handler for mode commands.
         * @param handler Callback function invoked when a message is received on the mode command topic.
         * @return Pointer to this Climate for method chaining.
         * @note Command topic is auto-generated as home/{uniqueId}/commands/mode_set.
         */
        Climate* setModeCommandHandler(std::function<void(String)> handler);

        /**
         * @brief Set the callback handler for target temperature commands.
         * @param handler Callback function invoked when a message is received on the temperature command topic.
         * @return Pointer to this Climate for method chaining.
         * @note Command topic is auto-generated as home/{uniqueId}/commands/temperature_set.
         */
        Climate* setTargetTemperatureCommandHandler(std::function<void(String)> handler);

        /**
         * @brief Set the list of supported climate modes.
         * @param modes Vector of mode strings (e.g., "off", "heat", "cool", "auto", "dry").
         * @return Pointer to this Climate for method chaining.
         */
        Climate* setSupportedModes(const std::vector<String>& modes);

        /**
         * @brief Add this climate entity to a Home Assistant device.
         * @param device Pointer to the Device instance to add this component to.
         */
        void addToDevice(Device* device);

        /**
         * @brief Serialize climate entity configuration to JSON for MQTT Discovery.
         * @param device Pointer to the parent Device (for default topic resolution).
         * @param obj JsonObject reference to write configuration into.
         */
        void serializeToJson(Device* device, JsonObject obj) override;

    private:
        /**
         * @brief Private constructor - use Climate::create() factory method instead.
         */
        Climate(const String& uniqueId, const String& name);

        int _minTemp = 5;
        int _maxTemp = 30;
        float _tempStep = 0.5;
        String _tempUnit = "C";

        String _currentTemperatureTemplate;
        String _targetTemperatureTemplate;
        String _modeStateTemplate;

        String _modeCommandTopic;
        String _targetTemperatureCommandTopic;

        std::vector<String> _supportedModes;

        friend class Device;
    };
}
