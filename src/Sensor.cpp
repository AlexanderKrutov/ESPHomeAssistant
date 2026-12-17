#include "Sensor.h"
#include "Device.h"

namespace HA {

    Sensor* Sensor::create(const String& uniqueId, const String& name) {
        return new Sensor(uniqueId, name);
    }

    Sensor::Sensor(const String& uniqueId, const String& name)
        : Component("sensor", uniqueId, name) {
    }

    Sensor* Sensor::setStateTopic(const String& topic) {
        _stateTopic = topic;
        return this;
    }

    Sensor* Sensor::setAvailabilityTopic(const String& topic) {
        _availabilityTopic = topic;
        return this;
    }

    Sensor* Sensor::setValueTemplate(const String& tpl) {
        _valueTemplate = tpl;
        return this;
    }

    Sensor* Sensor::setUnitOfMeasure(const String& unit) {
        _unitOfMeasure = unit;
        return this;
    }

    Sensor* Sensor::setDeviceClass(DeviceClass deviceClass) {
        _deviceClass = deviceClassToString(deviceClass);
        return this;
    }

    Sensor* Sensor::setIcon(const String& icon) {
        _icon = icon;
        return this;
    }

    Sensor* Sensor::setEntityCategory(EntityCategory category) {
        _entityCategory = entityCategoryToString(category);
        return this;
    }

    Sensor* Sensor::setSuggestedDisplayPrecision(int precision) {
        _suggestedDisplayPrecision = precision;
        return this;
    }

    void Sensor::addToDevice(Device* device) {
        device->addComponent(*this);
    }

    void Sensor::serializeToJson(Device* device, JsonObject obj) {
        // Write base properties
        serializeBaseToJson(obj);

        // Set state and availability topics (use device topics if not customized)
        obj["stat_t"] = _stateTopic.isEmpty() ? device->getStatusTopic() : _stateTopic;
        obj["avty_t"] = _availabilityTopic.isEmpty() ? device->getAvailabilityTopic() : _availabilityTopic;

        // Write optional properties if set
        if (!_valueTemplate.isEmpty()) obj["val_tpl"] = _valueTemplate;
        if (!_unitOfMeasure.isEmpty()) obj["unit_of_meas"] = _unitOfMeasure;
        if (!_deviceClass.isEmpty()) obj["dev_cla"] = _deviceClass;
        if (!_icon.isEmpty()) obj["icon"] = _icon;
        if (!_entityCategory.isEmpty()) obj["ent_cat"] = _entityCategory;
        if (_suggestedDisplayPrecision >= 0) obj["sug_dsp_prc"] = _suggestedDisplayPrecision;
    }

}
