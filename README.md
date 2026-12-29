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
| `HA::sendToTopic(topic, message)` | Publish a message to an MQTT topic |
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
    ->setStateTopic("custom/topic")        // Optional custom topic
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
    ->setStateTopic("sensors/door")
    ->addToDevice(device);
```

### Event

```cpp
// Button press event
HA::Event::create("button_001", "Button Pressed")
    ->setEventTypes({"pressed", "double_pressed", "held"})
    ->setIcon("mdi:button-pointer")
    ->setStateTopic("events/button")
    ->addToDevice(device);
```

### Climate

```cpp
// HVAC climate entity
HA::Climate::create("climate_001", "Thermostat")
    ->setMinTemp(15)
    ->setMaxTemp(30)
    ->setTempStep(0.5)
    ->setTempUnit("C")
    ->setSupportedModes({"off", "heat", "cool", "auto"})
    ->setCurrentTemperatureTopic("sensors/current_temp")
    ->setTargetTemperatureTopic("sensors/target_temp")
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
    ->addToDevice(device);
```

### Alarm Control Panel

```cpp
// Security alarm panel
HA::AlarmControlPanel::create("alarm_001", "Alarm")
    ->setCode("1234")
    ->setSupportedModes({"arm_home", "arm_away", "arm_night"})
    ->setCommandHandler(onAlarmCommand)
    ->addToDevice(device);
```

### Switch

```cpp
// Relay switch
HA::Switch::create("switch_001", "Relay")
    ->setIcon("mdi:toggle-switch")
    ->setCommandHandler(onSwitchCommand)
    ->addToDevice(device);
```

### Command Handlers

Command topics are auto-generated using the pattern `home/{uniqueId}/commands/{entity_type}`. Register a handler function to receive messages:

```cpp
// Climate entity with command handlers
HA::Climate::create("climate_001", "Thermostat")
    ->setMinTemp(15)
    ->setMaxTemp(30)
    ->setTempStep(0.5)
    ->setTempUnit("C")
    ->setSupportedModes({"off", "heat", "cool", "auto"})
    ->setModeCommandHandler(onModeChanged)           // Topic: home/climate_001/commands/mode_set
    ->setTargetTemperatureCommandHandler(onTempChanged)  // Topic: home/climate_001/commands/temperature_set
    ->addToDevice(device);

// Alarm panel with command handler
HA::AlarmControlPanel::create("alarm_001", "Alarm")
    ->setCode("1234")
    ->setCommandHandler(onAlarmCommand)              // Topic: home/alarm_001/commands/set
    ->addToDevice(device);

// Switch with command handler
HA::Switch::create("switch_001", "My Switch")
    ->setCommandHandler(onSwitchCommand)             // Topic: home/switch_001/commands/switch
    ->addToDevice(device);

// Callback handlers
void onModeChanged(String mode) {
    Serial.println("Mode changed: " + mode);
}

void onTempChanged(String temperature) {
    Serial.println("Temp changed: " + temperature);
}

void onAlarmCommand(String command) {
    Serial.println("Alarm command: " + command);
}

void onSwitchCommand(String state) {
    Serial.println("Switch state: " + state);
}
```

### Custom Logger

```cpp
void myLogger(String message) {
    // Send to custom destination (e.g., file, network)
    Serial.print("[MY] ");
    Serial.println(message);
}

// Set custom logger
HA::setLogger(myLogger);

// Use default Serial logger
HA::setLogger(nullptr);
```

## Entity Categories

| Category | Description | UI Behavior |
|----------|-------------|-------------|
| `None` | Regular entity | Always visible |
| `Diagnostic` | Diagnostic data | Hidden by default (advanced mode) |
| `Config` | Configuration entity | Hidden by default |

## Device Classes

The library supports all Home Assistant device classes:

### Sensors
- `Temperature`, `Humidity`, `Pressure`, `Power`, `Voltage`, `Current`
- `Battery`, `SignalStrength`, `Speed`, `Illuminance`
- `CarbonDioxide`, `ParticulateMatter` (PM1, PM2.5, PM10)
- And many more...

### Binary Sensors
- `Motion`, `Presence`, `Door`, `Window`, `Lock`
- `Smoke`, `GasDetected`, `Water`, `Vibration`
- `Connectivity`, `Plug`, `Run`

## MQTT Topics

The library uses the following topic structure:

| Topic | Purpose |
|-------|---------|
| `homeassistant/device/{id}/config` | Device discovery configuration |
| `homeassistant/device/{id}/status` | Device status topic |
| `homeassistant/device/{id}/availability` | Device availability (online/offline) |
| `{custom}/sensor/{id}/config` | Sensor discovery configuration |
| `{custom}/sensor/{id}/state` | Sensor state updates |

## Home Assistant Discovery Payload

Each entity is registered with a JSON configuration:

```json
{
    "p": "sensor",
    "uniq_id": "temp_001",
    "name": "Temperature",
    "stat_t": "homeassistant/device/device_001/status",
    "avty_t": "homeassistant/device/device_001/availability",
    "dev_cla": "temperature",
    "unit_of_meas": "°C",
    "sug_dsp_prc": 1,
    "icon": "mdi:thermometer"
}
```

## Project Structure

```
lib/ESPHomeAssistant/
├── library.json          # PlatformIO library manifest
├── README.md             # This file
├── LICENSE               # MIT License
├── src/
│   ├── ESPHomeAssistant.h/.cpp   # Main entry point
│   ├── Device.h/.cpp                   # Device entity
│   ├── Component.h/.cpp                # Base component class
│   ├── Sensor.h/.cpp                   # Sensor entity
│   ├── BinarySensor.h/.cpp             # Binary sensor entity
│   ├── Climate.h/.cpp                  # Climate entity
│   ├── Event.h/.cpp                    # Event entity
│   ├── EntityCategory.h                # Entity categories enum
│   └── DeviceClass.h                   # Device classes enum
└── examples/
    └── BasicExample/               # Minimal example project
        ├── platformio.ini
        └── src/
            └── main.cpp
```

## PlatformIO Registry

This library is optimized for PlatformIO Registry:

- **Name:** `ESPHomeAssistant`
- **Version:** 1.0.0
- **Framework:** Arduino
- **Platform:** Espressif 32
- **Dependencies:** ArduinoJson ^7.0.0

To publish to PlatformIO Registry:

```bash
# Install PlatformIO CLI
pip install -U platformio

# Login to PlatformIO Registry
pio account login

# Publish the library
cd lib/ESPHomeAssistant
pio lib publish
```

## GitHub Repository Setup

For automatic publishing, configure:

1. **Repository Settings:**
   - Set repository visibility (public)
   - Add topics: `arduino`, `esp32`, `home-assistant`, `mqtt`, `sensor`

2. **GitHub Actions** (optional CI):
   - Add `.github/workflows/release.yml` for automated releases

3. **Tags:**
   - Create git tags for versioning: `git tag -a v1.0.0 -m "Version 1.0.0"`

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
