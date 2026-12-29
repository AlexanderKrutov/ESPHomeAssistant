/**
 * Basic Example for ESPHomeAssistant Library
 * 
 * This example demonstrates how to:
 * 1. Create a Home Assistant device
 * 2. Add multiple sensor types (Temperature, Humidity, Pressure)
 * 3. Configure MQTT connection
 * 4. Initialize and run the Home Assistant integration
 * 
 * Required hardware: ESP32 development board
 * Required services: MQTT broker (e.g., Home Assistant Mosquitto addon)
 */

#include <Arduino.h>
#include <WiFi.h>
#include "ESPHomeAssistant.h"

// ============================================================================
// Configuration - UPDATE THESE VALUES FOR YOUR NETWORK
// ============================================================================

// WiFi credentials
const char* WIFI_SSID = "your_wifi_ssid";
const char* WIFI_PASSWORD = "your_wifi_password";

// MQTT broker settings
const char* MQTT_SERVER = "192.168.1.100";  // MQTT broker IP address
const int MQTT_PORT = 1883;
const char* MQTT_USER = "";                 // Leave empty if no auth
const char* MQTT_PASS = "";                 // Leave empty if no auth

// ============================================================================
// WiFi Connection Helper
// ============================================================================

void connectWiFi() {
    Serial.print("Connecting to WiFi: ");
    Serial.println(WIFI_SSID);
    
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    WiFi.setAutoReconnect(true);
    
    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 30) {
        delay(500);
        Serial.print(".");
        attempts++;
    }
    
    if (WiFi.status() == WL_CONNECTED) {
        Serial.println();
        Serial.print("WiFi connected. IP: ");
        Serial.println(WiFi.localIP());
    } else {
        Serial.println();
        Serial.println("WARNING: WiFi connection failed!");
    }
}

// ============================================================================
// Mock Sensor Functions (replace with your actual sensor code)
// ============================================================================

float getTemperature() {
    // Replace with actual temperature reading
    return 23.5;
}

float getHumidity() {
    // Replace with actual humidity reading
    return 45.0;
}

float getPressure() {
    // Replace with actual pressure reading
    return 1013.25;
}

float targetTemp = 23.5;

String thermostatMode = "auto";
String switchState = "OFF";
String sirenState = "OFF";
String alarmState = "DISARMED";

std::function<void(String)> tagPublisher;


String onDeviceStateRequested() {
    JsonDocument doc;
    
    doc["temperature"] = String(getTemperature(), 1);
    doc["humidity"] = String(getHumidity(), 1);
    doc["pressure"] = String(getPressure(), 1);
    doc["thermostat_cur_temp"] = String(getTemperature(), 1);
    doc["thermostat_target_temp"] = String(targetTemp, 1);
    doc["thermostat_mode"] = thermostatMode;
    doc["alarm_state"] = alarmState;
    doc["switch_state"] = switchState;
    doc["siren_state"] = sirenState;
    
    String payload;
    serializeJson(doc, payload);
    doc.clear();

    return payload;
}

// Command handlers 
void onThermostatModeChanged(String mode) {
    thermostatMode = mode;
}

void onThermostatTargetTempChanged(String temperature) {
    targetTemp = temperature.toFloat();
}

void onSwitchStateChanged(String state) {
    switchState = state;
}

void onAlarmStateChanged(String state) {
    alarmState = state;
}

void onSirenStateChanged(String state) {
    sirenState = state;
}

// ============================================================================
// Setup - Initialize everything
// ============================================================================

void setup() {
    // Initialize serial port for debugging
    Serial.begin(115200);
    delay(100);
    Serial.println();
    Serial.println("=== ESPHomeAssistant Basic Example ===");
    
    // Connect to WiFi
    //connectWiFi();
    
    // Get unique device ID from MAC address
    String id = WiFi.macAddress();
    id.replace(":", "");

    String deviceId = "testdevice_" + id;
    
    // Configure MQTT connection
    HA::setConnection(MQTT_SERVER, MQTT_PORT, MQTT_USER, MQTT_PASS, 10);

    // Create Home Assistant device with configuration
    auto device = HA::Device::create(deviceId, "Test device")
        ->setManufacturer("Example Corp")
        ->setModel("ESP32")
        ->setHardwareVersion("1.0")
        ->setSoftwareVersion("1.0.0")
        ->setStateProvider(onDeviceStateRequested);
    
    // Add Temperature Sensor
    HA::Sensor::create("temp_" + id, "Temperature")
        ->setDeviceClass(HA::DeviceClass::Temperature)
        ->setUnitOfMeasure("°C")
        ->setValueTemplate("{{ value_json.temperature | is_defined }}")
        ->setSuggestedDisplayPrecision(1)
        ->setIcon("mdi:thermometer")
        ->addToDevice(device);
    
    // Add Humidity Sensor
    HA::Sensor::create("humidity_" + id, "Humidity")
        ->setDeviceClass(HA::DeviceClass::Humidity)
        ->setUnitOfMeasure("%")
        ->setValueTemplate("{{ value_json.humidity | is_defined }}")
        ->setSuggestedDisplayPrecision(0)
        ->setIcon("mdi:water-percent")
        ->addToDevice(device);
    
    // Add Pressure Sensor
    HA::Sensor::create("pressure_" + id, "Atm. pressure")
        ->setDeviceClass(HA::DeviceClass::Pressure)
        ->setUnitOfMeasure("hPa")
        ->setSuggestedDisplayPrecision(1)
        ->setValueTemplate("{{ value_json.pressure | is_defined }}")
        ->setIcon("mdi:weather-cloudy")
        ->addToDevice(device);

    HA::Climate::create("thermostat_" + id, "My thermostat")
        ->setMinTemp(15)
        ->setMaxTemp(30)
        ->setTempStep(0.5)
        ->setTempUnit("C")
        ->setSupportedModes({"off", "heat", "cool", "auto"})
        // states
        ->setCurrentTemperatureTemplate("{{ value_json.thermostat_cur_temp }}")
        ->setModeStateTemplate("{{ value_json.thermostat_mode }}")
        ->setTargetTemperatureTemplate("{{ value_json.thermostat_target_temp }}")
        // commands
        ->setModeCommandHandler(onThermostatModeChanged)
        ->setTargetTemperatureCommandHandler(onThermostatTargetTempChanged)
        ->addToDevice(device);

    HA::AlarmControlPanel::create("alarm_panel_" + id, "Alarm panel")
        ->setCode("1234")
        ->setSupportedModes({"arm_away"})
        ->setValueTemplate("{{ value_json.alarm_state }}")
        ->setCommandHandler(onAlarmStateChanged)
        ->addToDevice(device);

    HA::Switch::create("switch_" + id, "Allow pairing")
        ->setValueTemplate("{{ value_json.switch_state }}")
        ->setCommandHandler(onSwitchStateChanged)
        ->setIcon("mdi:human-greeting-proximity")
        ->addToDevice(device);

    // Siren example with tones and volume control
    HA::Siren::create("siren_" + id, "Test Siren")
        ->setValueTemplate("{{ value_json.siren_state }}")
        ->setAvailableTones({"bell", "fire", "alarm"})
        ->setSupportDuration(true)
        ->setSupportVolumeSet(true)
        ->setCommandHandler(onSirenStateChanged)
        ->setIcon("mdi:alarm")
        ->addToDevice(device);

    HA::TagScanner::create("tag_" + id, "RFID Scanner")
        ->setPublisher(tagPublisher)
        ->addToDevice(device);

    // Publish tag when needed
    // tagPublisher("a1b2c3d4");
    
    // Initialize Home Assistant integration
    HA::initialize(device);

    Serial.println("Device discovery payload:\n\n" + device->serializeToJson());

    delete device;

    Serial.println("Home Assistant integration initialized!");
    Serial.println("Check Home Assistant -> Settings -> Devices & services for your new device.");
}

// ============================================================================
// Main Loop
// ============================================================================

void loop() {
    // Call HA::loop() periodically
    // This handles:
    // - MQTT reconnection
    // - State publishing
    // - Message processing
    // - Discovery updates
    
    bool mqttConnected = HA::loop();
    
    if (!mqttConnected) {
        Serial.println("MQTT disconnected - will retry automatically");
    }
    
    delay(1000);  // 1 second delay
}
