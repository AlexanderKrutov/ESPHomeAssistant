#include "Device.h"
#include "AlarmControlPanel.h"

namespace HA {
    /**
     * @brief Factory method implementation to create a new AlarmControlPanel instance.
     */
    AlarmControlPanel* AlarmControlPanel::create(const String& uniqueId, const String& name) {
        return new AlarmControlPanel(uniqueId, name);
    }

    /**
     * @brief Private constructor.
     */
    AlarmControlPanel::AlarmControlPanel(const String& uniqueId, const String& name)
        : Component("alarm_control_panel", uniqueId, name) {
    }

    AlarmControlPanel* AlarmControlPanel::setAvailabilityTopic(const String& topic) {
        _availabilityTopic = topic;
        return this;
    }

    AlarmControlPanel* AlarmControlPanel::setStateTopic(const String& topic) {
        _stateTopic = topic;
        return this;
    }

    AlarmControlPanel* AlarmControlPanel::setValueTemplate(const String& templateStr) {
        _valueTemplate = templateStr;
        return this;
    }

    AlarmControlPanel* AlarmControlPanel::setCommandHandler(void (*handler)(String message)) {
        _commandTopic = "home/" + _uniqueId + "/commands/set";
        addTopicSubscription(_commandTopic, handler);
        return this;
    }

    AlarmControlPanel* AlarmControlPanel::setCommandTemplate(const String& templateStr) {
        _commandTemplate = templateStr;
        return this;
    }

    AlarmControlPanel* AlarmControlPanel::setPayloadDisarm(const String& payload) {
        _payloadDisarm = payload;
        return this;
    }

    AlarmControlPanel* AlarmControlPanel::setPayloadArmHome(const String& payload) {
        _payloadArmHome = payload;
        return this;
    }

    AlarmControlPanel* AlarmControlPanel::setPayloadArmAway(const String& payload) {
        _payloadArmAway = payload;
        return this;
    }

    AlarmControlPanel* AlarmControlPanel::setPayloadArmNight(const String& payload) {
        _payloadArmNight = payload;
        return this;
    }

    AlarmControlPanel* AlarmControlPanel::setPayloadArmVacation(const String& payload) {
        _payloadArmVacation = payload;
        return this;
    }

    AlarmControlPanel* AlarmControlPanel::setPayloadPending(const String& payload) {
        _payloadPending = payload;
        return this;
    }

    AlarmControlPanel* AlarmControlPanel::setPayloadTriggered(const String& payload) {
        _payloadTriggered = payload;
        return this;
    }

    AlarmControlPanel* AlarmControlPanel::setCommandDisarm(const String& payload) {
        _commandDisarm = payload;
        return this;
    }

    AlarmControlPanel* AlarmControlPanel::setCommandArmHome(const String& payload) {
        _commandArmHome = payload;
        return this;
    }

    AlarmControlPanel* AlarmControlPanel::setCommandArmAway(const String& payload) {
        _commandArmAway = payload;
        return this;
    }

    AlarmControlPanel* AlarmControlPanel::setCommandArmNight(const String& payload) {
        _commandArmNight = payload;
        return this;
    }

    AlarmControlPanel* AlarmControlPanel::setCommandArmVacation(const String& payload) {
        _commandArmVacation = payload;
        return this;
    }

    AlarmControlPanel* AlarmControlPanel::setCode(const String& code) {
        _code = code;
        return this;
    }

    AlarmControlPanel* AlarmControlPanel::setCodeArmRequired(bool required) {
        _codeArmRequired = required;
        return this;
    }

    AlarmControlPanel* AlarmControlPanel::setCodeDisarmRequired(bool required) {
        _codeDisarmRequired = required;
        return this;
    }

    AlarmControlPanel* AlarmControlPanel::setSupportedModes(const std::vector<String>& modes) {
        for (const auto& mode : modes) {
            _supportedModes.push_back(mode);
        }
        return this;
    }

    /**
     * @brief Add this alarm panel entity to a Home Assistant device.
     */
    void AlarmControlPanel::addToDevice(Device* device) {
        device->addComponent(this);
    }

    /**
     * @brief Checks if mode is supported.
     * @param mode Mode string (like "arm_home", "disarm", "trigger", etc).
     * @return true, if mode is supported.
     */
    static bool isModeSupported(const std::vector<String>& modes, const char* mode) {
        for (const auto& m : modes) {
            if (m == mode) return true;
        }
        return false;
    }

    /**
     * @brief Serialize alarm panel entity configuration to JSON for Home Assistant MQTT Discovery.
     */
    void AlarmControlPanel::serializeToJson(Device* device, JsonObject obj) {
        // Write base properties
        serializeBaseToJson(obj);

        // Set state and availability topics (use device topics if not customized)
        obj["stat_t"] = _stateTopic.isEmpty() ? device->getStatusTopic() : _stateTopic;
        obj["avty_t"] = _availabilityTopic.isEmpty() ? device->getAvailabilityTopic() : _availabilityTopic;

        // State template, if defined
        if (!_valueTemplate.isEmpty()) {
            obj["val_tpl"] = _valueTemplate;
        }

        // Command topic
        if (!_commandTopic.isEmpty()) {
            obj["cmd_t"] = _commandTopic;
        }

        if (!_commandTemplate.isEmpty()) {
             obj["cmd_tpl"] = _commandTemplate;
        }

        // "disarm" is supported by default.
        obj["pl_disarm"] = _payloadDisarm;
        obj["cmd_disarm"] = _commandDisarm;
        
        if (isModeSupported(_supportedModes, "arm_home")) {
            obj["pl_arm_home"] = _payloadArmHome;
            obj["cmd_arm_home"] = _commandArmHome;
        }
        if (isModeSupported(_supportedModes, "arm_away")) {
            obj["pl_arm_away"] = _payloadArmAway;
            obj["cmd_arm_away"] = _commandArmAway;
        }
        if (isModeSupported(_supportedModes, "arm_night")) {
            obj["pl_arm_night"] = _payloadArmNight;
            obj["cmd_arm_night"] = _commandArmNight;
        }
        if (isModeSupported(_supportedModes, "arm_vacation")) {
            obj["pl_arm_vacation"] = _payloadArmVacation;
            obj["cmd_arm_vacation"] = _commandArmVacation;
        }
        if (isModeSupported(_supportedModes, "pending")) {
            obj["pl_pending"] = _payloadPending;
        }
        if (isModeSupported(_supportedModes, "triggered")) {
            obj["pl_triggered"] = _payloadTriggered;
        }

        // Code configuration
        if (!_code.isEmpty()) {
            obj["code"] = _code;
        }
        if (!_codeArmRequired) {
            obj["code_arm_required"] = false;
        }
        if (!_codeDisarmRequired) {
            obj["code_disarm_required"] = false;
        }

        // Supported modes as JSON array
        if (!_supportedModes.empty()) {
            JsonArray modes = obj["supported_features"].to<JsonArray>();
            for (const auto& mode : _supportedModes) {
                modes.add(mode);
            }
        }
    }
}