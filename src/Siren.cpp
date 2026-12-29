#include <Arduino.h>

#include "Device.h"
#include "Siren.h"

namespace HA {

    Siren* Siren::create(const String& uniqueId, const String& name) {
        return new Siren(uniqueId, name);
    }

    Siren::Siren(const String& uniqueId, const String& name)
        : Component("siren", uniqueId, name) {
    }

    Siren* Siren::setValueTemplate(const String& templateStr) {
        _valueTemplate = templateStr;
        return this;
    }

    Siren* Siren::setCommandHandler(std::function<void(String)> handler) {
        _commandTopic = "home/" + _uniqueId + "/commands/siren";
        addTopicSubscription(_commandTopic, handler);
        return this;
    }

    Siren* Siren::setPayloadOn(const String& payload) {
        _payloadOn = payload;
        return this;
    }

    Siren* Siren::setPayloadOff(const String& payload) {
        _payloadOff = payload;
        return this;
    }

    Siren* Siren::setStateOn(const String& payload) {
        _stateOn = payload;
        return this;
    }

    Siren* Siren::setStateOff(const String& payload) {
        _stateOff = payload;
        return this;
    }

    Siren* Siren::setAvailableTones(const std::vector<String>& tones) {
        for (const auto& tone : tones) {
            _availableTones.push_back(tone);
        }
        return this;
    }

    Siren* Siren::setSupportDuration(bool support) {
        _supportDuration = support;
        return this;
    }

    Siren* Siren::setSupportVolumeSet(bool support) {
        _supportVolumeSet = support;
        return this;
    }

    Siren* Siren::setIcon(const String& icon) {
        _icon = icon;
        return this;
    }

    Siren* Siren::setEntityCategory(EntityCategory category) {
        _entityCategory = entityCategoryToString(category);
        return this;
    }

    Siren* Siren::setEnabledByDefault(bool enabled) {
        _enabledByDefault = enabled;
        return this;
    }

    Siren* Siren::setVisibleByDefault(bool visible) {
        _visibleByDefault = visible;
        return this;
    }

    void Siren::addToDevice(Device* device) {
        device->addComponent(this);
    }

    void Siren::serializeToJson(Device* device, JsonObject obj) {
        serializeBaseToJson(obj);

        // availability_topic (use device availability topic)
        obj["avty_t"] = device->getAvailabilityTopic();

        // state_topic
        if (!_stateTopic.isEmpty()) {
            obj["state_t"] = _stateTopic;
        }

        // value_template
        if (!_valueTemplate.isEmpty()) {
            obj["val_tpl"] = _valueTemplate;
        }

        // command_topic
        if (!_commandTopic.isEmpty()) {
            obj["cmd_t"] = _commandTopic;
        }

        // payload_on / payload_off
        obj["pl_on"] = _payloadOn;
        obj["pl_off"] = _payloadOff;

        // state_on / state_off
        if (!_stateOn.isEmpty())  obj["stat_on"]  = _stateOn;
        if (!_stateOff.isEmpty()) obj["stat_off"] = _stateOff;

        // available_tones
        if (!_availableTones.empty()) {
            JsonArray tones = obj["avail_tones"].to<JsonArray>();
            for (const auto& tone : _availableTones) {
                tones.add(tone);
            }
        }

        // support_duration
        obj["dur"] = _supportDuration;

        // support_volume_set
        obj["vol"] = _supportVolumeSet;

        // optional fields
        if (!_icon.isEmpty())           obj["icon"]        = _icon;
        if (!_entityCategory.isEmpty()) obj["ent_cat"]     = _entityCategory;

        if (!_enabledByDefault) obj["en"] = false;
        if (!_visibleByDefault) obj["v"]  = false;
    }

}
