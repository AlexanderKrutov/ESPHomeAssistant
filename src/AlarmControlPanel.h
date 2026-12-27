#pragma once

#include <vector>

#include "Component.h"
#include "Device.h"

namespace HA {
    class Device;

    /**
     * @brief Alarm control panel entity for Home Assistant MQTT Discovery protocol.
     *
     * Represents an alarm system (e.g., security panel) that can be discovered
     * and controlled via Home Assistant. Supports arm/disarm modes, state topics,
     * command topics, and availability.
     * @note Use AlarmControlPanel::create() factory method to create instances.
     */
    class AlarmControlPanel : public Component {
    public:
        /**
         * @brief Factory method to create a new AlarmControlPanel instance.
         * @param uniqueId Unique identifier for the alarm panel entity.
         * @param name Human-readable name for the entity.
         * @return Pointer to newly created AlarmControlPanel instance.
         * @note Constructor is private; use create() factory method only.
         */
        static AlarmControlPanel* create(const String& uniqueId, const String& name);

        /**
         * @brief Set the MQTT topic for availability status.
         * @param topic MQTT topic string for availability messages.
         * @return Pointer to this for method chaining.
         */
        AlarmControlPanel* setAvailabilityTopic(const String& topic);

        /**
         * @brief Set the MQTT topic for receiving the current alarm state.
         * @param topic MQTT topic for alarm state messages.
         * @return Pointer to this for method chaining.
         */
        AlarmControlPanel* setStateTopic(const String& topic);

        /**
         * @brief Set the MQTT template for extracting current alarm state.
         * @param topic Optional JSON template to extract target temperature value.
         * @return Pointer to this for method chaining.
         */
        AlarmControlPanel* setValueTemplate(const String& templateStr);

        /**
         * @brief Set the MQTT topic for sending arm/disarm commands.
         * @param topic MQTT topic to publish alarm commands.
         * @param handler Callback function invoked when a message is received on this topic.
         * @return Pointer to this for method chaining.
         */
        AlarmControlPanel* setCommandTopic(const String& topic, void (*handler)(String message) = nullptr);

        /**
         * @brief Set the MQTT template for extracting command.
         * @param topic Optional JSON template to extract command.
         * @return Pointer to this for method chaining.
         */
        AlarmControlPanel* setCommandTemplate(const String& templateStr);

        /**
         * @brief Set the payload value that represents the "disarmed" state.
         * @param payload Payload string (default "DISARMED").
         * @return Pointer to this for method chaining.
         */
        AlarmControlPanel* setPayloadDisarm(const String& payload);

        /**
         * @brief Set the payload value that represents the "armed home" state.
         * @param payload Payload string (default "ARMED_HOME").
         * @return Pointer to this for method chaining.
         */
        AlarmControlPanel* setPayloadArmHome(const String& payload);

        /**
         * @brief Set the payload value that represents the "armed away" state.
         * @param payload Payload string (default "ARMED_AWAY").
         * @return Pointer to this for method chaining.
         */
        AlarmControlPanel* setPayloadArmAway(const String& payload);

        /**
         * @brief Set the payload value that represents the "armed night" state.
         * @param payload Payload string (default "ARMED_NIGHT").
         * @return Pointer to this for method chaining.
         */
        AlarmControlPanel* setPayloadArmNight(const String& payload);

        /**
         * @brief Set the payload value that represents the "armed vacation" state.
         * @param payload Payload string (default "ARMED_VACATION").
         * @return Pointer to this for method chaining.
         */
        AlarmControlPanel* setPayloadArmVacation(const String& payload);

        /**
         * @brief Set the payload value that represents the "pending" state.
         * @param payload Payload string (default "PENDING").
         * @return Pointer to this for method chaining.
         */
        AlarmControlPanel* setPayloadPending(const String& payload);

        /**
         * @brief Set the payload value that represents the "triggered" state.
         * @param payload Payload string (default "TRIGGERED").
         * @return Pointer to this for method chaining.
         */
        AlarmControlPanel* setPayloadTriggered(const String& payload);

        /**
         * @brief Set the payload value used to disarm the alarm.
         * @param payload Payload string (default "DISARM").
         * @return Pointer to this for method chaining.
         */
        AlarmControlPanel* setCommandDisarm(const String& payload);

        /**
         * @brief Set the payload value used to arm the alarm in home mode.
         * @param payload Payload string (default "ARM_HOME").
         * @return Pointer to this for method chaining.
         */
        AlarmControlPanel* setCommandArmHome(const String& payload);

        /**
         * @brief Set the payload value used to arm the alarm in away mode.
         * @param payload Payload string (default "ARM_AWAY").
         * @return Pointer to this for method chaining.
         */
        AlarmControlPanel* setCommandArmAway(const String& payload);

        /**
         * @brief Set the payload value used to arm the alarm in night mode.
         * @param payload Payload string (default "ARM_NIGHT").
         * @return Pointer to this for method chaining.
         */
        AlarmControlPanel* setCommandArmNight(const String& payload);

        /**
         * @brief Set the payload value used to arm the alarm in vacation mode.
         * @param payload Payload string (default "ARM_VACATION").
         * @return Pointer to this for method chaining.
         */
        AlarmControlPanel* setCommandArmVacation(const String& payload);

        /**
         * @brief Set the code required to arm/disarm the alarm.
         * @param code Code string (e.g., "1234").
         * @return Pointer to this for method chaining.
         */
        AlarmControlPanel* setCode(const String& code);

        /**
         * @brief Set whether the code is required for arm/disarm commands.
         * @param required True if code is required.
         * @return Pointer to this for method chaining.
         */
        AlarmControlPanel* setCodeArmRequired(bool required);

        /**
         * @brief Set whether the code is required to disarm.
         * @param required True if code is required to disarm.
         * @return Pointer to this for method chaining.
         */
        AlarmControlPanel* setCodeDisarmRequired(bool required);

        /**
         * @brief Set the list of supported alarm modes.
         * @param modes Vector of mode strings (e.g., "arm_home", "arm_away", "arm_night").
         * @return Pointer to this for method chaining.
         */
        AlarmControlPanel* setSupportedModes(const std::vector<String>& modes);

        /**
         * @brief Add this alarm panel entity to a Home Assistant device.
         * @param device Pointer to the Device instance to add this component to.
         */
        void addToDevice(Device* device);

        /**
         * @brief Serialize alarm panel entity configuration to JSON for MQTT Discovery.
         * @param device Pointer to the parent Device (for default topic resolution).
         * @param obj JsonObject reference to write configuration into.
         */
        void serializeToJson(Device* device, JsonObject obj) override;

    private:
        /**
         * @brief Private constructor - use AlarmControlPanel::create() factory method instead.
         */
        AlarmControlPanel(const String& uniqueId, const String& name);

        String _availabilityTopic;
        String _stateTopic;
        String _commandTopic;
        String _commandTemplate;

        String _valueTemplate;

        String _payloadDisarm = "DISARMED";
        String _payloadArmHome = "ARMED_HOME";
        String _payloadArmAway = "ARMED_AWAY";
        String _payloadArmNight = "ARMED_NIGHT";
        String _payloadArmVacation = "ARMED_VACATION";
        String _payloadPending = "PENDING";
        String _payloadTriggered = "TRIGGERED";

        String _commandDisarm = "DISARM";
        String _commandArmHome = "ARM_HOME";
        String _commandArmAway = "ARM_AWAY";
        String _commandArmNight = "ARM_NIGHT";
        String _commandArmVacation = "ARM_VACATION";

        String _code;
        bool _codeArmRequired = true;
        bool _codeDisarmRequired = true;

        std::vector<String> _supportedModes;

        friend class Device;
    };
}