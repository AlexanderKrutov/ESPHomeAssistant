#pragma once

#include <vector>
#include <ArduinoJson.h>
#include "Component.h"

namespace HA {

    class Component;

    /**
     * @brief Represents a Home Assistant device with configurable properties and components.
     * @note Uses builder pattern for fluent configuration (returns this pointer for chaining).
     * @note Use Device::create() factory method to create instances - constructor is private.
     */
    class Device {
    public:
        /**
         * @brief Create a new Device instance using the factory method.
         * @param id Unique device identifier.
         * @param name Human-readable device name.
         * @return Pointer to the created Device.
         * @note Device() constructor is private; use this factory method only.
         */
        static Device* create(const String& id, const String& name);

        /**
         * @brief Destructor for Device - clears component list.
         */
        ~Device();

        /**
         * @brief Set unique device identifier.
         * @param id Device ID string.
         * @return Pointer to this Device for method chaining.
         */
        Device* setDeviceId(const String& id);

        /**
         * @brief Set human-readable device name.
         * @param name Device display name.
         * @return Pointer to this Device for method chaining.
         */
        Device* setDeviceName(const String& name);

        /**
         * @brief Set software version string.
         * @param version Software version (e.g., "1.0.0").
         * @return Pointer to this Device for method chaining.
         */
        Device* setSoftwareVersion(const String& version);

        /**
         * @brief Set hardware version string.
         * @param version Hardware version (e.g., "1.0").
         * @return Pointer to this Device for method chaining.
         */
        Device* setHardwareVersion(const String& version);

        /**
         * @brief Set device manufacturer name.
         * @param mf Manufacturer name string.
         * @return Pointer to this Device for method chaining.
         */
        Device* setManufacturer(const String& mf);

        /**
         * @brief Set device model name.
         * @param mdl Model name string.
         * @return Pointer to this Device for method chaining.
         */
        Device* setModel(const String& mdl);

        /**
         * @brief Set custom URL for device configuration page.
         * @param url Device configuration URL.
         * @return Pointer to this Device for method chaining.
         */
        Device* setCustomUrl(const String& url);

        /**
         * @brief Set origin name for device grouping in Home Assistant.
         * @param name Origin name string.
         * @return Pointer to this Device for method chaining.
         */
        Device* setOriginName(const String& name);

        /**
         * @brief Set origin software version for device grouping.
         * @param version Origin software version.
         * @return Pointer to this Device for method chaining.
         */
        Device* setOriginSwVersion(const String& version);

        /**
         * @brief Set state provider callback for device status topic.
         * @param provider Function returning JSON state string.
         * @return Pointer to this Device for method chaining.
         */
        Device* setStateProvider(String (*provider)(void));

        /**
         * @brief Serialize device configuration to JSON string.
         * @return JSON string containing device info and components.
         */
        String serializeToJson();

        /**
         * @brief Get unique device identifier.
         * @return Device ID string.
         */
        String getDeviceId() const;

        /**
         * @brief Get MQTT discovery topic for this device.
         * @return Discovery topic string.
         */
        String getDiscoveryTopic() const;

        /**
         * @brief Get MQTT status topic for device state updates.
         * @return Status topic string.
         */
        String getStatusTopic() const;

        /**
         * @brief Get state provider callback function.
         * @return Function pointer for state provider.
         */
        String (*getStateProvider())(void);

        /**
         * @brief Get MQTT availability topic for device online/offline status.
         * @return Availability topic string.
         */
        String getAvailabilityTopic() const;

        /**
         * @brief Add a component (Sensor, BinarySensor, etc.) to this device.
         * @param component Pointer to the Component to add.
         * @return Pointer to this Device for method chaining.
         * @note The Device does NOT take ownership of the component.
         * @note Adding the same component to multiple devices is not allowed — subsequent calls are ignored.
         */
        Device* addComponent(Component* component);

        /**
         * @brief Get all registered components.
         * @return Vector of component pointers.
         */
        const std::vector<Component*>& getComponents() const { return _components; }

    private:
        /**
         * @brief Private constructor - use Device::create() factory method instead.
         * @note Initializes default values from WiFi MAC address.
         */
        Device();

        String _deviceId;
        String _deviceName;
        String _manufacturer;
        String _model;
        String _swVersion;
        String _hwVersion;
        String _customUrl;
        String _originName;
        String _originSwVersion;
        String (*_stateProvider)(void);
        std::vector<Component*> _components;
    };

}
