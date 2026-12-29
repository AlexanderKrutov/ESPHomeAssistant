#include "Event.h"
#include "Device.h"
#include "ESPHomeAssistant.h"

namespace HA {
    /**
     * @brief Constructor implementation for Event entity.
     */
    Event::Event(const String& uniqueId, const String& name)
        : Component("event", uniqueId, name) {
    }

    /**
     * @brief Factory method implementation to create a new Event instance.
     */
    Event* Event::create(const String& uniqueId, const String& name) {
        return new Event(uniqueId, name);
    }

    /**
     * @brief Set and initialize the event publisher to be called externally.
     */
    Event* Event::setPublisher(std::function<void(String)>& publisher) {
        _stateTopic = "/home/" + _uniqueId + "/event";
        String topic = _stateTopic;
        publisher = [topic](String payload) {
            HA::sendToTopic(topic, payload);
        };
        return this;
    }

    /**
     * @brief Set the MQTT topic for availability status.
     */
    Event* Event::setAvailabilityTopic(const String& topic) {
        _availabilityTopic = topic;
        return this;
    }

    /**
     * @brief Set the list of supported event types.
     */
    Event* Event::setEventTypes(const std::vector<String>& eventTypes) {
        _eventTypes = eventTypes;
        return this;
    }

    /**
     * @brief Set a custom icon for the event entity.
     */
    Event* Event::setIcon(const String& icon) {
        _icon = icon;
        return this;
    }

    /**
     * @brief Set the entity category for UI organization.
     */
    Event* Event::setEntityCategory(EntityCategory category) {
        _entityCategory = entityCategoryToString(category);
        return this;
    }

    /**
     * @brief Add this event entity to a Home Assistant device.
     */
    void Event::addToDevice(Device* device) {
        device->addComponent(this);
    }

    /**
     * @brief Serialize event entity configuration to JSON for Home Assistant MQTT Discovery.
     * 
     * Builds the JSON payload with all configured properties. Uses device-level default
     * topics for state and availability if not customized. Event types are serialized
     * as a JSON array under the "event_types" key.
     */
    void Event::serializeToJson(Device* device, JsonObject obj) {
        // Write base properties (type, unique_id, name) from Component base class
        serializeBaseToJson(obj);

        // Set state and availability topics (use device topics if not customized)
        obj["stat_t"] = _stateTopic.isEmpty() ? device->getStatusTopic() : _stateTopic;
        obj["avty_t"] = _availabilityTopic.isEmpty() ? device->getAvailabilityTopic() : _availabilityTopic;

        // Write optional icon if set
        if (!_icon.isEmpty()) obj["icon"] = _icon;
        // Write entity category if set (e.g., "diagnostic", "config")
        if (!_entityCategory.isEmpty()) obj["ent_cat"] = _entityCategory;

        // Serialize event types as JSON array if configured
        if (!_eventTypes.empty()) {
            JsonArray eventTypes = obj["event_types"].to<JsonArray>();
            for (const auto& eventType : _eventTypes) {
                eventTypes.add(eventType);
            }
        }
    }
}