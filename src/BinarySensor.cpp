#include "BinarySensor.h"
#include "Device.h"

namespace HA {

    BinarySensor* BinarySensor::create(const String& uniqueId, const String& name) {
        return new BinarySensor(uniqueId, name);
    }

    BinarySensor::BinarySensor(const String& uniqueId, const String& name)
        : Component("binary_sensor", uniqueId, name) {
    }

    BinarySensor* BinarySensor::setAvailabilityTopic(const String& topic) {
        _availabilityTopic = topic;
        return this;
    }

    BinarySensor* BinarySensor::setStateTopic(const String& topic) {
        _stateTopic = topic;
        return this;
    }

    BinarySensor* BinarySensor::setValueTemplate(const String& tpl) {
        _valueTemplate = tpl;
        return this;
    }

    BinarySensor* BinarySensor::setDeviceClass(DeviceClass deviceClass) {
        _deviceClass = deviceClassToString(deviceClass);
        return this;
    }

    BinarySensor* BinarySensor::setIcon(const String& icon) {
        _icon = icon;
        return this;
    }

    BinarySensor* BinarySensor::setEntityCategory(EntityCategory category) {
        _entityCategory = entityCategoryToString(category);
        return this;
    }

    void BinarySensor::addToDevice(Device* device) {
        device->addComponent(*this);
    }

    void BinarySensor::serializeToJson(Device* device, JsonObject obj) {
        // Write base properties
        serializeBaseToJson(obj);

        // Set state and availability topics (use device topics if not customized)
        obj["stat_t"] = _stateTopic.isEmpty() ? device->getStatusTopic() : _stateTopic;
        obj["avty_t"] = _availabilityTopic.isEmpty() ? device->getAvailabilityTopic() : _availabilityTopic;

        // Write optional properties if set
        if (!_valueTemplate.isEmpty()) obj["val_tpl"] = _valueTemplate;
        if (!_deviceClass.isEmpty()) obj["dev_cla"] = _deviceClass;
        if (!_icon.isEmpty()) obj["icon"] = _icon;
        if (!_entityCategory.isEmpty()) obj["ent_cat"] = _entityCategory;
    }

}
