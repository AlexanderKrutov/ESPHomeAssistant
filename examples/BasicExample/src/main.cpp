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

#include <WiFi.h>
#include <ArduinoJson.h>
#include <ESPHomeAssistant.h>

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

// ============================================================================
// Device State Provider
// ============================================================================

String onDeviceStateRequested() {
    DynamicJsonDocument doc(512);
    
    doc["temperature"] = String(getTemperature(), 1);
    doc["humidity"] = String(getHumidity(), 1);
    doc["pressure"] = String(getPressure(), 1);
    
    String payload;
    serializeJson(doc, payload);
    return payload;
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
    connectWiFi();
    
    // Get unique device ID from MAC address
    String deviceId = WiFi.macAddress();
    deviceId.replace(":", "");
    
    // Configure MQTT connection
    HA::setConnection(MQTT_SERVER, MQTT_PORT, MQTT_USER, MQTT_PASS, 10);
    
    // Create Home Assistant device with configuration
    auto device = HA::Device::create("esp32_" + deviceId, "ESP32 Weather Station")
        ->setManufacturer("Example Corp")
        ->setModel("ESP32-S3")
        ->setHardwareVersion("1.0")
        ->setSoftwareVersion("1.0.0")
        ->setStateProvider(onDeviceStateRequested);
    
    // Add Temperature Sensor
    HA::Sensor::create("temp_" + deviceId, "Temperature")
        ->setDeviceClass(HA::DeviceClass::Temperature)
        ->setUnitOfMeasure("°C")
        ->setSuggestedDisplayPrecision(1)
        ->setIcon("mdi:thermometer")
        ->addToDevice(device);
    
    // Add Humidity Sensor
    HA::Sensor::create("humidity_" + deviceId, "Humidity")
        ->setDeviceClass(HA::DeviceClass::Humidity)
        ->setUnitOfMeasure("%")
        ->setSuggestedDisplayPrecision(0)
        ->setIcon("mdi:water-percent")
        ->addToDevice(device);
    
    // Add Pressure Sensor
    HA::Sensor::create("pressure_" + deviceId, "Pressure")
        ->setDeviceClass(HA::DeviceClass::AtmosphericPressure)
        ->setUnitOfMeasure("hPa")
        ->setSuggestedDisplayPrecision(1)
        ->setIcon("mdi:weather-cloudy")
        ->addToDevice(device);
    
    // Initialize Home Assistant integration
    // This will:
    // 1. Connect to MQTT broker
    // 2. Publish device discovery configuration
    // 3. Start publishing device state periodically
    HA::initialize(device);
    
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
