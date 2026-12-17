#pragma once

#include <Arduino.h>

namespace HA {
    /**
     * @brief Entity category enum for Home Assistant UI organization.
     * 
     * Categories determine how entities are displayed in the Home Assistant UI.
     * Diagnostic entities are hidden by default and shown in advanced mode.
     * Config entities are used for configuration-related entities.
     */
    enum class EntityCategory {
        None,           ///< Regular entity, visible in standard UI mode
        Diagnostic,     ///< Diagnostic entity, hidden by default (advanced mode)
        Config          ///< Configuration entity for device settings
    };
}

/**
 * @brief Convert EntityCategory enum to Home Assistant string representation.
 * @param category EntityCategory enum value to convert.
 * @return String representation ("diagnostic", "config", or empty string for None).
 */
static String entityCategoryToString(HA::EntityCategory category) {
    switch (category) {
        case HA::EntityCategory::Diagnostic: return "diagnostic";
        case HA::EntityCategory::Config: return "config";
        default: return "";
    }
}
