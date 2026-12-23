#include <Arduino.h>

#include "Device.h"
#include "TagScanner.h"

namespace HA {
    TagScanner* TagScanner::create(const String& uniqueId, const String& name) {
        return new TagScanner(uniqueId, name);
    }

    TagScanner::TagScanner(const String& uniqueId, const String& name)
        : Component("tag", uniqueId, name) {
    }

    TagScanner* TagScanner::setTopic(const String& topic) {
        _topic = topic;
        return this;
    }

    TagScanner* TagScanner::setValueTemplate(const String& tpl) {
        _valueTemplate = tpl;
        return this;
    }

    void TagScanner::addToDevice(Device* device) {
        device->addComponent(this);
    }

    void TagScanner::serializeToJson(Device* device, JsonObject obj) {
        serializeBaseToJson(obj);

        // topic (required) - MQTT topic subscribed to receive tag scanned events
        obj["topic"] = _topic;

        // value_template (optional) - defines a template that returns a tag ID
        if (!_valueTemplate.isEmpty()) {
            obj["value_template"] = _valueTemplate;
        }
    }
}
