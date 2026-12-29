# ESPHomeAssistant

Home Assistant MQTT Device Auto Discovery library for ESP32.

This library simplifies integrating ESP32 devices with Home Assistant using the MQTT Discovery protocol. It automatically registers sensors, binary sensors, events, and climate entities with Home Assistant, and publishes device state updates via MQTT.

## Features

- **Automatic Device Discovery** - Home Assistant automatically detects and configures your ESP32 device
- **Multiple Entity Types** - Support for Sensors, Binary Sensors, Events, and Climate entities
- **Builder Pattern API** - Fluent, chainable configuration interface
- **MQTT Integration** - Full MQTT publish/subscribe support with auto-reconnection
- **Device State Publishing** - Automatic periodic state updates via JSON payloads
- **Custom Logging** - Configurable logging callback or Serial output
- **Thread Safe** - Mutex-protected critical sections for FreeRTOS

## Requirements

- **ESP32** (Arduino framework)
- **ArduinoJson** v7.0.0+ (automatically installed via PlatformIO)
- **MQTT Broker** (Home Assistant with MQTT Add-on, Mosquitto, etc.)

## Installation

### PlatformIO

Add to your `platformio.ini`:

```ini
lib_deps =
    AlexanderKrutov/ESPHomeAssistant@^1.0.0
```

Or use local library path:

```ini
lib_deps =
    ESPHomeAssistant
lib_deps_folder = lib
```

### Arduino IDE

1. Download the library as ZIP
2. Sketch → Include Library → Add .ZIP Library...

## Quick Start

```cpp
#include <ESPHomeAssistant.h>

void setup() {
    Serial.begin(115200);
    
    // Configure MQTT connection
    HA::setConnection("192.168.1.100", 1883, "user", "password", 10);
    
    // Create device with components
    auto device = HA::Device::create("my_device", "My ESP32 Device")
        ->setModel("ESP32")
        ->setSoftwareVersion("1.0.0");
    
    // Add a temperature sensor
    HA::Sensor::create("temp_001", "Temperature")
        ->setDeviceClass(HA::DeviceClass::Temperature)
        ->setUnitOfMeasure("°C")
        ->addToDevice(device);
    
    // Initialize Home Assistant integration
    HA::initialize(device);
}

void loop() {
    HA::loop();  // Call periodically
    delay(1000);
}
```

## API Reference

### Global Functions

| Function | Description |
|----------|-------------|
| `HA::setConnection(server, port, user, password, reportPeriod)` | Set MQTT broker connection parameters |
| `HA::setLogger(callback)` | Set custom logging callback (nullptr = Serial) |
| `HA::initialize(device)` | Initialize the Home Assistant integration |
| `HA::loop()` | Main loop - call periodically, returns MQTT connection status |

### Device

```cpp
// Create device using factory method
auto device = HA::Device::create("device_id", "Device Name")
    ->setModel("ESP32-S3")
    ->setManufacturer("My Company")
    ->setSoftwareVersion("1.0.0")
    ->setHardwareVersion("1.0")
    ->setCustomUrl("http://192.168.1.100/config")
    ->setOriginName("ESP32 Project")
    ->setOriginSwVersion("2024.01");
```

### Sensor

```cpp
// Temperature sensor
HA::Sensor::create("temp_001", "Temperature")
    ->setDeviceClass(HA::DeviceClass::Temperature)
    ->setUnitOfMeasure("°C")
    ->setSuggestedDisplayPrecision(1)
    ->setIcon("mdi:thermometer")
    ->setEntityCategory(HA::EntityCategory::Diagnostic)
    ->setValueTemplate("{{ value | round(1) }}")  // Optional template
    ->addToDevice(device);

// Humidity sensor
HA::Sensor::create("hum_001", "Humidity")
    ->setDeviceClass(HA::DeviceClass::Humidity)
    ->setUnitOfMeasure("%")
    ->addToDevice(device);

// Atmospheric pressure sensor
HA::Sensor::create("press_001", "Pressure")
    ->setDeviceClass(HA::DeviceClass::AtmosphericPressure)
    ->setUnitOfMeasure("hPa")
    ->addToDevice(device);
```

### Binary Sensor

```cpp
// Connectivity sensor
HA::BinarySensor::create("conn_001", "Connection")
    ->setDeviceClass(HA::DeviceClass::Connectivity)
    ->setEntityCategory(HA::EntityCategory::Diagnostic)
    ->setIcon("mdi:signal")
    ->addToDevice(device);

// Door sensor
HA::BinarySensor::create("door_001", "Door")
    ->setDeviceClass(HA::DeviceClass::Door)
    ->addToDevice(device);
```

### Event

```cpp
std::function<void(String)> eventPublisher;

// Event
HA::Event::create("button_001", "Button Pressed")
    ->setEventTypes({"pressed", "double_pressed", "held"})
    ->setPublisher(eventPublisher)  // Auto-generates topic: home/button_001/event
    ->addToDevice(device);

// Publish event when needed
eventPublisher("pressed");
```

### Climate

```cpp
// Callback handlers for climate commands
void onModeChanged(String mode) {
    Serial.println("Mode changed: " + mode);
    // Apply mode change to HVAC controller
}

void onTempChanged(String temperature) {
    Serial.println("Temp changed: " + temperature);
    // Apply temperature change to HVAC controller
}

// HVAC climate entity
HA::Climate::create("climate_001", "Thermostat")
    ->setMinTemp(15)
    ->setMaxTemp(30)
    ->setTempStep(0.5)
    ->setTempUnit("C")
    ->setSupportedModes({"off", "heat", "cool", "auto"})
    ->setCurrentTemperatureTemplate("{{ value_json.temp }}")
    ->setTargetTemperatureTemplate("{{ value_json.target_temp }}")
    ->setModeStateTemplate("{{ value_json.mode }}")
    ->setModeCommandHandler(onModeChanged)
    ->setTargetTemperatureCommandHandler(onTempChanged)
    ->addToDevice(device);
```

### Button

```cpp
// Reboot button
HA::Button::create("reboot_001", "Reboot")
    ->setDeviceClass("reboot")
    ->setIcon("mdi:restart")
    ->setCommandHandler(onButtonPress)
    ->addToDevice(device);

// Button press handler
void onButtonPress(String payload) {
    Serial.println("Button pressed: " + payload);
    // Perform reboot or other action
}
```

### Alarm Control Panel

```cpp
// Callback handler for alarm commands
void onAlarmCommand(String command) {
    Serial.println("Alarm command: " + command);
    // Process arm/disarm command
}

// Security alarm panel
HA::AlarmControlPanel::create("alarm_001", "Alarm")
    ->setCode("1234")
    ->setSupportedModes({"arm_home", "arm_away", "arm_night"})
    ->setCommandHandler(onAlarmCommand)
    ->addToDevice(device);
```

### Switch

```cpp
// Callback handler for switch commands
void onSwitchCommand(String state) {
    Serial.println("Switch state: " + state);
    // Apply switch state change to relay
}

// Relay switch
HA::Switch::create("switch_001", "Relay")
    ->setIcon("mdi:toggle-switch")
    ->setCommandHandler(onSwitchCommand)
    ->addToDevice(device);
```

### Tag Scanner

```cpp
// Publisher callback for sending tag scanned events
std::function<void(String)> tagPublisher;

// RFID/NFC tag scanner
HA::TagScanner::create("tag_001", "RFID Scanner")
    ->setValueTemplate("{{ value_json.tag_id }}")
    ->setPublisher(tagPublisher)  // Auto-generates topic: home/tag_001/tags
    ->addToDevice(device);

// Publish tag ID when scanned
tagPublisher("a1b2c3d4");
```

## Entity Categories

| Category | Description | UI Behavior |
|----------|-------------|-------------|
| `None` | Regular entity | Always visible |
| `Diagnostic` | Diagnostic data | Hidden by default (advanced mode) |
| `Config` | Configuration entity | Hidden by default |

## License

MIT License - see [LICENSE](LICENSE) file for details.

## Contributing

Contributions are welcome! Please feel free to submit a Pull Request.

## Author

**Alexander Krutov**

## See Also

- [Home Assistant MQTT Discovery](https://www.home-assistant.io/integrations/mqtt/#mqtt-discovery)
- [ArduinoJson Documentation](https://arduinojson.org/)
- [ESP32 Arduino Framework](https://docs.platformio.org/en/latest/boards/espressif32.html)
