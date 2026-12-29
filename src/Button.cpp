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

    Button* Button::setAvailabilityTopic(const String& topic) {
        _availabilityTopic = topic;
        return this;
    }

    Button* Button::setAvailabilityTemplate(const String& templateStr) {
        _availabilityTemplate = templateStr;
        return this;
    }

    Button* Button::setCommandHandler(void (*handler)(String message)) {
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

        // availability_topic
        obj["avty_t"] = _availabilityTopic.isEmpty()
                            ? device->getAvailabilityTopic()
                            : _availabilityTopic;

        if (!_availabilityTemplate.isEmpty()) {
            obj["avty_tpl"] = _availabilityTemplate;
        }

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