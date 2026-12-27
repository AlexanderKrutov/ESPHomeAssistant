#pragma once

#include <Arduino.h>

namespace HA {
    /**
     * @brief Device class enum for Home Assistant sensor entities.
     * 
     * Maps to Home Assistant sensor device_class strings as documented at:
     * https://www.home-assistant.io/integrations/sensor/#device-class
     * (Home Assistant 2026.12.3)
     */
    enum class DeviceClass {
        None,                        ///< Generic sensor, no device class

        // --- Air quality / gases ---
        AbsoluteHumidity,            ///< g/m³, mg/m³
        Aqi,                         ///< Air quality index (no unit)
        CarbonDioxide,               ///< ppm
        CarbonMonoxide,              ///< ppb, ppm, µg/m³, mg/m³
        NitrogenDioxide,             ///< ppb, ppm, µg/m³
        NitrogenMonoxide,            ///< ppb, µg/m³
        NitrousOxide,                ///< µg/m³
        Ozone,                       ///< ppb, ppm, µg/m³
        Pm1,                         ///< µg/m³
        Pm25,                        ///< µg/m³
        Pm4,                         ///< µg/m³
        Pm10,                        ///< µg/m³
        SulphurDioxide,              ///< ppb, µg/m³
        VolatileOrganicCompounds,    ///< µg/m³, mg/m³
        VolatileOrganicCompoundsParts, ///< ppm, ppb

        // --- Electrical ---
        ApparentPower,               ///< mVA, VA, kVA
        Current,                     ///< A, mA, µA
        Power,                       ///< mW, W, kW, MW, GW, TW
        PowerFactor,                 ///< no unit or %
        ReactivePower,               ///< mvar, var, kvar

        // --- Energy ---
        Energy,                      ///< J, kJ, MJ, GJ, mWh, Wh, kWh, MWh, GWh, TWh, cal, kcal, Mcal, Gcal, thm
        EnergyDistance,              ///< kWh/100km, Wh/km, mi/kWh, km/kWh
        EnergyStorage,               ///< Stored energy (battery)

        // --- Environment ---
        Area,                        ///< m², cm², km², mm², in², ft², yd², mi², ac, ha
        Conductivity,                ///< S/cm, mS/cm, µS/cm
        Distance,                    ///< km, m, cm, mm, mi, nmi, yd, ft, in
        Duration,                    ///< d, h, min, s, ms, µs
        Frequency,                   ///< mHz, Hz, kHz, MHz, GHz
        Gas,                         ///< L, m³, ft³, CCF, MCF
        Humidity,                    ///< %
        Illuminance,                 ///< lx
        Irradiance,                  ///< W/m², BTU/(h·ft²)
        Moisture,                    ///< %
        Ph,                          ///< pH value (no unit)
        Precipitation,               ///< cm, in, mm
        PrecipitationIntensity,      ///< in/d, in/h, mm/d, mm/h
        Pressure,                    ///< mPa, Pa, hPa, kPa, bar, cbar, mbar, mmHg, inHg, inH₂O, psi, atm
        Temperature,                 ///< °C, °F, K
        TemperatureDelta,            ///< °C, °F, K
        WindDirection,               ///< °
        WindSpeed,                   ///< Beaufort, ft/s, in/s, km/h, kn, m/min, m/s, mm/s, mph

        // --- Data ---
        DataRate,                    ///< bit/s, kbit/s, Mbit/s, Gbit/s, B/s, kB/s, MB/s, GB/s, KiB/s, MiB/s, GiB/s
        DataSize,                    ///< bit, kbit, ... YiB

        // --- Other ---
        Battery,                     ///< %
        BloodGlucoseConcentration,   ///< mg/dL, mmol/L
        Date,                        ///< A date
        Enum,                        ///< Fixed list of text states
        Monetary,                    ///< ISO 4217 currency code (EUR, USD, ...)
        SignalStrength,              ///< dB, dBm
        SoundPressure,               ///< dB, dBA
        Speed,                       ///< Beaufort, ft/s, in/d, in/h, in/s, km/h, kn, m/min, m/s, mph, mm/d, mm/h, mm/s
        Timestamp,                   ///< Date and time
        Uptime,                      ///< Date and time device last started
        VolumeFlowRate,              ///< m³/h, m³/min, m³/s, ft³/min, L/h, L/min, L/s, gal/d, gal/h, gal/min, mL/s
        VolumeStorage,               ///< L, mL, gal, fl. oz., m³, ft³, CCF, MCF
        Water,                       ///< L, gal, m³, ft³, CCF, MCF
        Weight                       ///< kg, g, mg, µg, oz, lb, st
    };
}

static String deviceClassToString(HA::DeviceClass deviceClass) {
    switch (deviceClass) {
        case HA::DeviceClass::None: return "";
        // --- Air quality / gases ---
        case HA::DeviceClass::AbsoluteHumidity: return "absolute_humidity";
        case HA::DeviceClass::Aqi: return "aqi";
        case HA::DeviceClass::CarbonDioxide: return "carbon_dioxide";
        case HA::DeviceClass::CarbonMonoxide: return "carbon_monoxide";
        case HA::DeviceClass::NitrogenDioxide: return "nitrogen_dioxide";
        case HA::DeviceClass::NitrogenMonoxide: return "nitrogen_monoxide";
        case HA::DeviceClass::NitrousOxide: return "nitrous_oxide";
        case HA::DeviceClass::Ozone: return "ozone";
        case HA::DeviceClass::Pm1: return "pm1";
        case HA::DeviceClass::Pm25: return "pm25";
        case HA::DeviceClass::Pm4: return "pm4";
        case HA::DeviceClass::Pm10: return "pm10";
        case HA::DeviceClass::SulphurDioxide: return "sulphur_dioxide";
        case HA::DeviceClass::VolatileOrganicCompounds: return "volatile_organic_compounds";
        case HA::DeviceClass::VolatileOrganicCompoundsParts: return "volatile_organic_compounds_parts";
        // --- Electrical ---
        case HA::DeviceClass::ApparentPower: return "apparent_power";
        case HA::DeviceClass::Current: return "current";
        case HA::DeviceClass::Power: return "power";
        case HA::DeviceClass::PowerFactor: return "power_factor";
        case HA::DeviceClass::ReactivePower: return "reactive_power";
        // --- Energy ---
        case HA::DeviceClass::Energy: return "energy";
        case HA::DeviceClass::EnergyDistance: return "energy_distance";
        case HA::DeviceClass::EnergyStorage: return "energy_storage";
        // --- Environment ---
        case HA::DeviceClass::Area: return "area";
        case HA::DeviceClass::Conductivity: return "conductivity";
        case HA::DeviceClass::Distance: return "distance";
        case HA::DeviceClass::Duration: return "duration";
        case HA::DeviceClass::Frequency: return "frequency";
        case HA::DeviceClass::Gas: return "gas";
        case HA::DeviceClass::Humidity: return "humidity";
        case HA::DeviceClass::Illuminance: return "illuminance";
        case HA::DeviceClass::Irradiance: return "irradiance";
        case HA::DeviceClass::Moisture: return "moisture";
        case HA::DeviceClass::Ph: return "ph";
        case HA::DeviceClass::Precipitation: return "precipitation";
        case HA::DeviceClass::PrecipitationIntensity: return "precipitation_intensity";
        case HA::DeviceClass::Pressure: return "pressure";
        case HA::DeviceClass::Temperature: return "temperature";
        case HA::DeviceClass::TemperatureDelta: return "temperature_delta";
        case HA::DeviceClass::WindDirection: return "wind_direction";
        case HA::DeviceClass::WindSpeed: return "wind_speed";
        // --- Data ---
        case HA::DeviceClass::DataRate: return "data_rate";
        case HA::DeviceClass::DataSize: return "data_size";
        // --- Other ---
        case HA::DeviceClass::Battery: return "battery";
        case HA::DeviceClass::BloodGlucoseConcentration: return "blood_glucose_concentration";
        case HA::DeviceClass::Date: return "date";
        case HA::DeviceClass::Enum: return "enum";
        case HA::DeviceClass::Monetary: return "monetary";
        case HA::DeviceClass::SignalStrength: return "signal_strength";
        case HA::DeviceClass::SoundPressure: return "sound_pressure";
        case HA::DeviceClass::Speed: return "speed";
        case HA::DeviceClass::Timestamp: return "timestamp";
        case HA::DeviceClass::Uptime: return "uptime";
        case HA::DeviceClass::VolumeFlowRate: return "volume_flow_rate";
        case HA::DeviceClass::VolumeStorage: return "volume_storage";
        case HA::DeviceClass::Water: return "water";
        case HA::DeviceClass::Weight: return "weight";
        default: return "";
    }
}
