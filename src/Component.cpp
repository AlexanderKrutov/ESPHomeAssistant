#include "Component.h"
#include "Device.h"

namespace HA {

    Component::Component(const String& type, const String& uniqueId, const String& name)
        : _type(type), _uniqueId(uniqueId), _name(name) {
    }

    void Component::serializeBaseToJson(JsonObject obj) const {
        // Write base properties: type, unique_id, name
        obj["p"] = _type;
        obj["uniq_id"] = _uniqueId;
        obj["name"] = _name;
    }

    void Component::addToDevice(Device* device) {
        device->addComponent(this);
    }

    void Component::addTopicSubscription(const String& topic, void (*handler)(String message)) {
        _commandSubscriptions.push_back({topic, handler});
    }

}
