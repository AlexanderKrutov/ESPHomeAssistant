#include "Device.h"
#include <WiFi.h>

namespace HA {

    Device* Device::create(const String& id, const String& name) {
        Device* device = new Device();
        device->setDeviceId(id);
        device->setDeviceName(name);
        return device;
    }

    Device::Device() {
        // Generate default device ID from WiFi MAC address
        String id = WiFi.macAddress();
        id.replace(":", "");
        _deviceId = "device_" + id;
        _deviceName = "Device";
        _manufacturer = "Default manufacturer";
        _model = "Default model";
        _swVersion = "1.0.0";
        _hwVersion = "1.0";
        _customUrl = "";
        _originName = "Device";
        _originSwVersion = "1.0.0";
    }

    Device::~Device() {
        // Free all owned components
        for (auto* comp : _components) {
            delete comp;
        }
        _components.clear();
    }

    Device* Device::setDeviceId(const String& id) {
        _deviceId = id;
        return this;
    }

    Device* Device::setDeviceName(const String& name) {
        _deviceName = name;
        return this;
    }

    Device* Device::setSoftwareVersion(const String& version) {
        _swVersion = version;
        return this;
    }

    Device* Device::setHardwareVersion(const String& version) {
        _hwVersion = version;
        return this;
    }

    Device* Device::setManufacturer(const String& mf) {
        _manufacturer = mf;
        return this;
    }

    Device* Device::setModel(const String& mdl) {
        _model = mdl;
        return this;
    }

    Device* Device::setCustomUrl(const String& url) {
        _customUrl = url;
        return this;
    }

    Device* Device::setOriginName(const String& name) {
        _originName = name;
        return this;
    }

    Device* Device::setOriginSwVersion(const String& version) {
        _originSwVersion = version;
        return this;
    }

    Device* Device::setStateProvider(String (*provider)(void)) {
        _stateProvider = provider;
        return this;
    }

    Device* Device::addComponent(Component& component) {
        _components.push_back(&component);
        return this;
    }

    String Device::serializeToJson() {
        // Use DynamicJsonDocument for heap allocation (avoids stack overflow on ESP32)
        DynamicJsonDocument doc(1024);

        // Serialize device info
        JsonObject device = doc.createNestedObject("dev");
        device["ids"] = _deviceId;
        device["name"] = _deviceName;
        device["mf"] = _manufacturer;
        device["mdl"] = _model;
        device["sw"] = _swVersion; 
        device["hw"] = _hwVersion;
        if (!_customUrl.isEmpty()) {
            device["cu"] = _customUrl;
        }

        // Serialize origin info (required for device-based MQTT discovery)
        JsonObject origin = doc.createNestedObject("o");
        origin["name"] = _originName;
        origin["sw"] = _originSwVersion;
        
        // Serialize components
        JsonObject components = doc.createNestedObject("cmps");

        // Serialize each component
        for (auto* comp : _components) {
            JsonObject compObj = components.createNestedObject(comp->getUniqueId());
            comp->serializeToJson(this, compObj);
        }

        // Convert to string
        String result;
        serializeJson(doc, result);

        // Reset document for garbage collection
        doc.clear();
        
        return result;
    }

    String Device::getDeviceId() const {
        return _deviceId;
    }

    String Device::getDiscoveryTopic() const {
        return "homeassistant/device/" + _deviceId + "/config";
    }

    String Device::getStatusTopic() const {
        return "homeassistant/device/" + _deviceId + "/status";
    }

    String Device::getAvailabilityTopic() const {
        return "homeassistant/device/" + _deviceId + "/availability";
    }

    String (*Device::getStateProvider())(void) {
        return _stateProvider;
    }

}
