#include "Device.h"
#include "Climate.h"

namespace HA {
    /**
     * @brief Factory method implementation to create a new Climate instance.
     */
    Climate* Climate::create(const String& uniqueId, const String& name) {
        return new Climate(uniqueId, name);
    }

    /**
     * @brief Set minimum temperature for the climate entity.
     */
    Climate* Climate::setMinTemp(int temp) {
        _minTemp = temp;
        return this;
    }

    /**
     * @brief Set maximum temperature for the climate entity.
     */
    Climate* Climate::setMaxTemp(int temp) {
        _maxTemp = temp;
        return this;
    }

    /**
     * @brief Set temperature adjustment step size.
     */
    Climate* Climate::setTempStep(float step) {
        _tempStep = step;
        return this;
    }

    /**
     * @brief Set temperature unit for the climate entity.
     */
    Climate* Climate::setTempUnit(const String& unit) {
        _tempUnit = unit;
        return this;
    }

    /**
     * @brief Set the MQTT topic for availability status.
     */
    Climate* Climate::setAvailabilityTopic(const String& topic) {
        _availabilityTopic = topic;
        return this;
    }

    /**
     * @brief Set the topic and optional template for current temperature state.
     */
    Climate* Climate::setCurrentTemperatureTopic(const String& topic, const String& templateStr) {
        _currentTemperatureTopic = topic;
        if (!templateStr.isEmpty()) _currentTemperatureTemplate = templateStr;
        return this;
    }

    /**
     * @brief Set the topic and optional template for target temperature state.
     */
    Climate* Climate::setTargetTemperatureTopic(const String& topic, const String& templateStr) {
        _targetTemperatureTopic = topic;
        if (!templateStr.isEmpty()) _targetTemperatureTemplate = templateStr;
        return this;
    }

    /**
     * @brief Set the topic and optional template for climate mode state.
     */
    Climate* Climate::setModeStateTopic(const String& topic, const String& templateStr) {
        _modeStateTopic = topic;
        if (!templateStr.isEmpty()) _modeStateTemplate = templateStr;
        return this;
    }

    /**
     * @brief Set the MQTT topic for sending mode commands.
     */
    Climate* Climate::setModeCommandTopic(const String& topic) {
        _modeCommandTopic = topic;
        return this;
    }

    /**
     * @brief Set the MQTT topic for sending target temperature commands.
     */
    Climate* Climate::setTargetTemperatureCommandTopic(const String& topic) {
        _targetTemperatureCommandTopic = topic;
        return this;
    }

    /**
     * @brief Set the list of supported climate modes.
     */
    Climate* Climate::addSupportedModes(const std::vector<String>& modes) {
        for (const auto& mode : modes) {
            _supportedModes.push_back(mode);
        }
        return this;
    }

    /**
     * @brief Add this climate entity to a Home Assistant device.
     */
    void Climate::addToDevice(Device* device) {
        device->addComponent(*this);
    }

    /**
     * @brief Serialize climate entity configuration to JSON for Home Assistant MQTT Discovery.
     * 
     * Builds the JSON payload with all configured properties. Uses device-level default
     * topics for availability, current temperature, and target temperature if not customized.
     * Supported modes are serialized as a JSON array.
     */
    void Climate::serializeToJson(Device* device, JsonObject obj) {
        // Write base properties (type, unique_id, name) from Component base class
        serializeBaseToJson(obj);

        // Set temperature range and step configuration
        obj["min_temp"] = _minTemp;
        obj["max_temp"] = _maxTemp;
        obj["temp_step"] = _tempStep;
        obj["temp_unit"] = _tempUnit;

        // Set availability topic (use device default if not customized)
        obj["avty_t"] = _availabilityTopic.isEmpty() ? device->getAvailabilityTopic() : _availabilityTopic;

        // Set current temperature topic and optional template if configured
        if (!_currentTemperatureTopic.isEmpty()) {
            obj["curr_temp_t"] = _currentTemperatureTopic;
            if (!_currentTemperatureTemplate.isEmpty()) {
                obj["curr_temp_tpl"] = _currentTemperatureTemplate;
            }
        }

        // Set target temperature state topic and optional template if configured
        if (!_targetTemperatureTopic.isEmpty()) {
            obj["temp_stat_t"] = _targetTemperatureTopic;
            if (!_targetTemperatureTemplate.isEmpty()) {
                obj["temp_stat_tpl"] = _targetTemperatureTemplate;
            }
        }

        // Set mode state topic and optional template if configured
        if (!_modeStateTopic.isEmpty()) {
            obj["mode_stat_t"] = _modeStateTopic;
            if (!_modeStateTemplate.isEmpty()) {
                obj["mode_stat_tpl"] = _modeStateTemplate;
            }
        }

        // Set command topics if configured
        if (!_modeCommandTopic.isEmpty()) obj["mode_cmd_t"] = _modeCommandTopic;
        if (!_targetTemperatureCommandTopic.isEmpty()) obj["temp_cmd_t"] = _targetTemperatureCommandTopic;

        // Serialize supported modes as JSON array
        JsonArray modes = obj.createNestedArray("modes");
        for (const auto& mode : _supportedModes) {
            modes.add(mode);
        }
    }
}
