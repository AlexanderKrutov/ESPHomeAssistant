#include <Arduino.h>

#include "Device.h"
#include "Button.h"

namespace HA {

    Button* Button::create(const String& uniqueId, const String& name) {
        return new Button(uniqueId, name);
    }

    Button::Button(const String& uniqueId, const String& name)
        : Component("button", uniqueId, name) {
    }

    Button* Button::setCommandHandler(std::function<void(String)> handler) {
        _commandTopic = "home/" + _uniqueId + "/commands/press";
        addTopicSubscription(_commandTopic, handler);
        return this;
    }

    Button* Button::setPayloadPress(const String& payload) {
        _payloadPress = payload;
        return this;
    }

    Button* Button::setDeviceClass(const String& deviceClass) {
        _deviceClass = deviceClass;
        return this;
    }

    Button* Button::setIcon(const String& icon) {
        _icon = icon;
        return this;
    }

    Button* Button::setEntityCategory(EntityCategory category) {
        _entityCategory = entityCategoryToString(category);
        return this;
    }

    Button* Button::setEnabledByDefault(bool enabled) {
        _enabledByDefault = enabled;
        return this;
    }

    Button* Button::setVisibleByDefault(bool visible) {
        _visibleByDefault = visible;
        return this;
    }

    void Button::addToDevice(Device* device) {
        device->addComponent(this);
    }

    void Button::serializeToJson(Device* device, JsonObject obj) {
        serializeBaseToJson(obj);

        // availability_topic (use device availability topic)
        obj["avty_t"] = device->getAvailabilityTopic();

        // command_topic (required)
        obj["cmd_t"] = _commandTopic;

        // payload_press
        obj["pl_prs"] = _payloadPress;

        // optional fields
        if (!_deviceClass.isEmpty())    obj["dev_cla"]     = _deviceClass;
        if (!_icon.isEmpty())           obj["icon"]        = _icon;
        if (!_entityCategory.isEmpty()) obj["ent_cat"]     = _entityCategory;

        if (!_enabledByDefault) obj["en"] = false;
        if (!_visibleByDefault) obj["v"]  = false;
    }

}