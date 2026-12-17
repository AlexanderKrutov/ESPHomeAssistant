#pragma once

#include <Arduino.h>

namespace HA {
    /**
     * @brief Device class enum for Home Assistant sensor/binary sensor entities.
     * 
     * Defines the type of measurement or state that a device reports. These classes
     * are used by Home Assistant to properly display and process sensor data.
     * Each value maps to a specific Home Assistant device_class string.
     * 
     * @see https://www.home-assistant.io/integrations/sensor/#device-class
     */
    enum class DeviceClass {
        // --- General/Default ---
        None,           ///< No specific device class assigned

        // --- Energy Measurements ---
        Energy,         ///< Energy consumption/production (kWh, J, etc.)

        // --- Power Measurements ---
        Power,          ///< Power (W, kW, MW)
        PowerFactor,    ///< Power factor (0-1, dimensionless)

        // --- Electrical Measurements ---
        Current,        ///< Electric current (A, mA)
        Voltage,        ///< Electric voltage (V, mV)

        // --- Pressure ---
        Pressure,       ///< Atmospheric or general pressure (hPa, mbar, Pa)

        // --- Temperature ---
        Temperature,    ///< Temperature (°C, °F, K)

        // --- Humidity ---
        Humidity,       ///< Relative humidity (%)

        // --- Signal ---
        SignalStrength, ///< WiFi/Bluetooth signal strength (dBm)

        // --- Sound ---
        SoundPressure,  ///< Sound pressure level (dB, dBA)

        // --- Speed ---
        Speed,          ///< General speed (m/s, km/h, mph)

        // --- Frequency ---
        Frequency,      ///< Frequency (Hz, kHz, MHz)

        // --- Gas/Air Quality ---
        Gas,            ///< General gas detection
        Illuminance,    ///< Light level (lux, lm/m²)
        Luminosity,     ///< Luminosity (alias for illuminance)
        NitrogenDioxide,///< NO₂ concentration (µg/m³)
        NitrousOxide,   ///< NOx concentration (µg/m³)
        Ozone,          ///< O₃ concentration (µg/m³)
        ParticulateMatter, ///< General PM concentration (µg/m³)
        Pm1,            ///< PM1.0 particles (µg/m³)
        Pm25,           ///< PM2.5 particles (µg/m³)
        Pm10,           ///< PM10 particles (µg/m³)
        SulfurDioxide,  ///< SO₂ concentration (µg/m³)
        VolatileOrganicCompounds, ///< VOCs (µg/m³)
        VolatileOrganicCompoundsParts, ///< VOCs in ppm
        Water,          ///< Water detection/level

        // --- Specific Gas Detection ---
        CarbonMonoxide, ///< CO detection (ppm)
        CarbonDioxide,  ///< CO₂ detection (ppm)
        Formaldehyde,   ///< HCHO detection (µg/m³)
        Smoke,          ///< Smoke detection

        // --- Battery ---
        Battery,        ///< Battery level (%)
        BatteryLow,     ///< Low battery state (binary)

        // --- State/Presence Detection ---
        Motion,         ///< Motion detection (binary)
        Presence,       ///< Presence detection (binary)
        Lock,           ///< Lock state (binary: locked/unlocked)
        LockJammed,     ///< Lock jammed state (binary)
        LockLocked,     ///< Lock locked state (binary)
        LockUnlocked,   ///< Lock unlocked state (binary)
        Open,           ///< Open state (binary)
        Opening,        ///< Opening state (binary: door/window)
        Door,           ///< Door state (binary)
        GarageDoor,     ///< Garage door state (binary)
        Window,         ///< Window state (binary)
        GasDetected,    ///< Gas detected state (binary)
        Cold,           ///< Cold state (binary)
        Heat,           ///< Heat state (binary)
        Light,          ///< Light detection (binary)
        Tamper,         ///< Tamper detection (binary)
        SmokeDetected,  ///< Smoke detected state (binary)
        Tampered,       ///< Tampered state (binary)
        Connectivity,   ///< Connectivity state (binary)
        Plug,           ///< Plug state (binary)
        Run,            ///< Running state (binary)
        Vibration,      ///< Vibration detection (binary)
        Update,         ///< Update available state (binary)
        Updating,       ///< Updating in progress state (binary)
        Problem,        ///< Problem detected state (binary)
        Safety,         ///< Safety state (binary)
        Sound,          ///< Sound detection (binary)
        Wake,           ///< Wake detection (binary)

        // --- Additional States ---
        BatteryCharging,///< Battery charging state (binary)

        // --- Phase-specific Measurements ---
        CurrentPhaseB,  ///< Phase B current (A)
        CurrentPhaseC,  ///< Phase C current (A)

        // --- Data ---
        Data,           ///< Generic data amount (bytes, bits)

        // --- Environmental ---
        Daylight,       ///< Daylight detection
        Moisture,       ///< Moisture/water leak detection (%)

        // --- Duration/Energy ---
        Duration,       ///< Duration (s, ms, min, h)
        EnergyStored,   ///< Stored energy amount (Wh, J)
        VolumeStorage,  ///< Storage volume (L, m³)
        VolumeFlowRate, ///< Volume flow rate (L/min, m³/h)
        WindSpeed,      ///< Wind speed (m/s, km/h)

        // --- Power Phase Measurements ---
        PowerPhaseA,    ///< Phase A power (W)
        PowerPhaseB,    ///< Phase B power (W)
        PowerPhaseC,    ///< Phase C power (W)

        // --- Voltage Phase Measurements ---
        VoltagePhaseA,  ///< Phase A voltage (V)
        VoltagePhaseB,  ///< Phase B voltage (V)
        VoltagePhaseC,  ///< Phase C voltage (V)

        // --- Mass ---
        Mass,           ///< Mass/weight (g, kg, lb, oz)

        // --- Reactive Power ---
        ReactivePower,  ///< Reactive power (VAR)

        // --- Timestamp ---
        Timestamp,      ///< Date/time value

        // --- Monetary ---
        Monetary,       ///< Currency/monetary value

        // --- Atmospheric Pressure ---
        AtmosphericPressure, ///< Atmospheric pressure (hPa, mbar, mmHg)

        // --- Luminous ---
        LuminousFlux,       ///< Luminous flux (lm)
        LuminousIrradiance, ///< Luminous irradiance (lm/m²)

        // --- Magnetic ---
        MagneticField,      ///< Magnetic field strength (µT, mT)
        MagneticFluxDensity ///< Magnetic flux density (T, µT)
    };
}

/**
 * @brief Convert DeviceClass enum to Home Assistant string representation.
 * 
 * Maps each DeviceClass enum value to its corresponding Home Assistant
 * device_class string (e.g., DeviceClass::Temperature → "temperature").
 * 
 * @param deviceClass DeviceClass enum value to convert.
 * @return String representation matching Home Assistant device_class names,
 *         or empty string for DeviceClass::None or unknown values.
 */
static String deviceClassToString(HA::DeviceClass deviceClass) {
    switch (deviceClass) {
        case HA::DeviceClass::None:
            return "";
        // --- Energy Measurements ---
        case HA::DeviceClass::Energy:
            return "energy";
        // --- Power Measurements ---
        case HA::DeviceClass::Power:
            return "power";
        case HA::DeviceClass::PowerFactor:
            return "power_factor";
        // --- Electrical Measurements ---
        case HA::DeviceClass::Current:
            return "current";
        case HA::DeviceClass::Voltage:
            return "voltage";
        // --- Pressure ---
        case HA::DeviceClass::Pressure:
            return "pressure";
        // --- Temperature ---
        case HA::DeviceClass::Temperature:
            return "temperature";
        // --- Humidity ---
        case HA::DeviceClass::Humidity:
            return "humidity";
        // --- Signal ---
        case HA::DeviceClass::SignalStrength:
            return "signal_strength";
        // --- Sound ---
        case HA::DeviceClass::SoundPressure:
            return "sound_pressure";
        // --- Speed ---
        case HA::DeviceClass::Speed:
            return "speed";
        // --- Frequency ---
        case HA::DeviceClass::Frequency:
            return "frequency";
        // --- Gas/Air Quality ---
        case HA::DeviceClass::Gas:
            return "gas";
        case HA::DeviceClass::Illuminance:
            return "illuminance";
        case HA::DeviceClass::Luminosity:
            return "luminosity";
        case HA::DeviceClass::NitrogenDioxide:
            return "nitrogen_dioxide";
        case HA::DeviceClass::NitrousOxide:
            return "nitrous_oxide";
        case HA::DeviceClass::Ozone:
            return "ozone";
        case HA::DeviceClass::ParticulateMatter:
            return "particulate_matter";
        case HA::DeviceClass::Pm1:
            return "pm1";
        case HA::DeviceClass::Pm25:
            return "pm25";
        case HA::DeviceClass::Pm10:
            return "pm10";
        case HA::DeviceClass::SulfurDioxide:
            return "sulfur_dioxide";
        case HA::DeviceClass::VolatileOrganicCompounds:
            return "volatile_organic_compounds";
        case HA::DeviceClass::VolatileOrganicCompoundsParts:
            return "volatile_organic_compounds_parts";
        case HA::DeviceClass::Water:
            return "water";
        // --- Specific Gas Detection ---
        case HA::DeviceClass::CarbonMonoxide:
            return "carbon_monoxide";
        case HA::DeviceClass::CarbonDioxide:
            return "carbon_dioxide";
        case HA::DeviceClass::Formaldehyde:
            return "formaldehyde";
        case HA::DeviceClass::Smoke:
            return "smoke";
        // --- Battery ---
        case HA::DeviceClass::Battery:
            return "battery";
        case HA::DeviceClass::BatteryLow:
            return "battery_low";
        // --- State/Presence Detection ---
        case HA::DeviceClass::Motion:
            return "motion";
        case HA::DeviceClass::Presence:
            return "presence";
        case HA::DeviceClass::Lock:
            return "lock";
        case HA::DeviceClass::LockJammed:
            return "lock_jammed";
        case HA::DeviceClass::LockLocked:
            return "lock_locked";
        case HA::DeviceClass::LockUnlocked:
            return "lock_unlocked";
        case HA::DeviceClass::Open:
            return "open";
        case HA::DeviceClass::Opening:
            return "opening";
        case HA::DeviceClass::Door:
            return "door";
        case HA::DeviceClass::GarageDoor:
            return "garage_door";
        case HA::DeviceClass::Window:
            return "window";
        case HA::DeviceClass::GasDetected:
            return "gas_detected";
        case HA::DeviceClass::Cold:
            return "cold";
        case HA::DeviceClass::Heat:
            return "heat";
        case HA::DeviceClass::Light:
            return "light";
        case HA::DeviceClass::Tamper:
            return "tamper";
        case HA::DeviceClass::SmokeDetected:
            return "smoke_detected";
        case HA::DeviceClass::Tampered:
            return "tampered";
        case HA::DeviceClass::Connectivity:
            return "connectivity";
        case HA::DeviceClass::Plug:
            return "plug";
        case HA::DeviceClass::Run:
            return "running";
        case HA::DeviceClass::Vibration:
            return "vibration";
        case HA::DeviceClass::Update:
            return "update";
        case HA::DeviceClass::Updating:
            return "updating";
        case HA::DeviceClass::Problem:
            return "problem";
        case HA::DeviceClass::Safety:
            return "safety";
        case HA::DeviceClass::Sound:
            return "sound";
        case HA::DeviceClass::Wake:
            return "wake";
        // --- Additional States ---
        case HA::DeviceClass::BatteryCharging:
            return "battery_charging";
        // --- Phase-specific Measurements ---
        case HA::DeviceClass::CurrentPhaseB:
            return "current_phase_b";
        case HA::DeviceClass::CurrentPhaseC:
            return "current_phase_c";
        // --- Data ---
        case HA::DeviceClass::Data:
            return "data";
        // --- Environmental ---
        case HA::DeviceClass::Daylight:
            return "daylight";
        // --- Duration/Energy ---
        case HA::DeviceClass::Duration:
            return "duration";
        case HA::DeviceClass::EnergyStored:
            return "energy_stored";
        case HA::DeviceClass::VolumeStorage:
            return "volume_storage";
        case HA::DeviceClass::VolumeFlowRate:
            return "volume_flow_rate";
        case HA::DeviceClass::WindSpeed:
            return "wind_speed";
        // --- Power Phase Measurements ---
        case HA::DeviceClass::PowerPhaseA:
            return "power_phase_a";
        case HA::DeviceClass::PowerPhaseB:
            return "power_phase_b";
        case HA::DeviceClass::PowerPhaseC:
            return "power_phase_c";
        // --- Voltage Phase Measurements ---
        case HA::DeviceClass::VoltagePhaseA:
            return "voltage_phase_a";
        case HA::DeviceClass::VoltagePhaseB:
            return "voltage_phase_b";
        case HA::DeviceClass::VoltagePhaseC:
            return "voltage_phase_c";
        // --- Mass ---
        case HA::DeviceClass::Mass:
            return "mass";
        // --- Reactive Power ---
        case HA::DeviceClass::ReactivePower:
            return "reactive_power";
        // --- Timestamp ---
        case HA::DeviceClass::Timestamp:
            return "timestamp";
        // --- Monetary ---
        case HA::DeviceClass::Monetary:
            return "monetary";
        // --- Atmospheric Pressure ---
        case HA::DeviceClass::AtmosphericPressure:
            return "atmospheric_pressure";
        // --- Luminous ---
        case HA::DeviceClass::LuminousFlux:
            return "luminous_flux";
        case HA::DeviceClass::LuminousIrradiance:
            return "luminous_irradiance";
        // --- Magnetic ---
        case HA::DeviceClass::MagneticField:
            return "magnetic_field";
        case HA::DeviceClass::MagneticFluxDensity:
            return "magnetic_flux_density";
        case HA::DeviceClass::Moisture:
            return "moisture";
        default:
            return "";
    }
}