#include <Arduino.h>

#include "Device.h"
#include "Switch.h"

namespace HA {
    Switch* Switch::create(const String& uniqueId, const String& name) {
        return new Switch(uniqueId, name);
    }

    Switch::Switch(const String& uniqueId, const String& name)
        : Component("switch", uniqueId, name) {
    }

    Switch* Switch::setAvailabilityTopic(const String& topic) {
        _availabilityTopic = topic;
        return this;
    }

    Switch* Switch::setAvailabilityTemplate(const String& templateStr) {
        _availabilityTemplate = templateStr;
        return this;
    }

    Switch* Switch::setStateTopic(const String& topic) {
        _stateTopic = topic;
        return this;
    }

    Switch* Switch::setValueTemplate(const String& templateStr) {
        _valueTemplate = templateStr;
        return this;
    }

    Switch* Switch::setCommandHandler(void (*handler)(String message)) {
        _commandTopic = "home/" + _uniqueId + "/commands/switch";
        addTopicSubscription(_commandTopic, handler);
        return this;
    }

    Switch* Switch::setPayloadOn(const String& payload) {
        _payloadOn = payload;
        return this;
    }

    Switch* Switch::setPayloadOff(const String& payload) {
        _payloadOff = payload;
        return this;
    }

    Switch* Switch::setStateOn(const String& payload) {
        _stateOn = payload;
        return this;
    }

    Switch* Switch::setStateOff(const String& payload) {
        _stateOff = payload;
        return this;
    }

    Switch* Switch::setIcon(const String& icon) {
        _icon = icon;
        return this;
    }

    Switch* Switch::setEntityCategory(EntityCategory category) {
        _entityCategory = entityCategoryToString(category);
        return this;
    }

    void Switch::addToDevice(Device* device) {
        device->addComponent(this);
    }

    void Switch::serializeToJson(Device* device, JsonObject obj) {
        serializeBaseToJson(obj);

        // availability_topic
        obj["avty_t"] = _availabilityTopic.isEmpty() ? device->getAvailabilityTopic() : _availabilityTopic;
        if (!_availabilityTemplate.isEmpty()) {
            obj["avty_tpl"] = _availabilityTemplate;
        }

        // state_topic
        obj["stat_t"] = _stateTopic.isEmpty()? device->getStatusTopic() : _stateTopic;

        // value_template
        if (!_valueTemplate.isEmpty()) {
            obj["val_tpl"] = _valueTemplate;
        }

        // command_topic (auto-generated)
        if (!_commandTopic.isEmpty()) {
            obj["cmd_t"] = _commandTopic;
        }

        // payload_on / payload_off
        obj["pl_on"] = _payloadOn;
        obj["pl_off"] = _payloadOff;

        // state_on / state_off
        if (!_stateOn.isEmpty())  obj["stat_on"]  = _stateOn;
        if (!_stateOff.isEmpty()) obj["stat_off"] = _stateOff;

        if (!_icon.isEmpty()) obj["icon"] = _icon;
        if (!_entityCategory.isEmpty()) obj["ent_cat"] = _entityCategory;
    }
}