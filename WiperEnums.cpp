/**
 * @file WiperEnums.cpp
 * @brief Implementation of enumeration utility functions for the Rain-Sensing Wiper System
 * @author Rain-Sensing Wiper System Team
 * @date 2024
 */

#include "WiperEnums.h"

std::string convertWiperSpeedToString(WindshieldWiperSpeed wiperSpeed) {
    // Convert wiper speed enumeration to human-readable string
    // Used for display purposes and logging throughout the system
    switch (wiperSpeed) {
        case WindshieldWiperSpeed::OFF: 
            return "OFF";        // Wipers completely stopped
        case WindshieldWiperSpeed::LOW: 
            return "LOW";        // Slow wiping for light rain
        case WindshieldWiperSpeed::MEDIUM: 
            return "MEDIUM";     // Moderate wiping for regular rain
        case WindshieldWiperSpeed::HIGH: 
            return "HIGH";       // Fast wiping for heavy rain
        default: 
            return "UNKNOWN";    // Fallback for invalid enum values
    }
}

std::string convertSprayModeToString(WaterSprayMode sprayMode) {
    // Convert spray mode enumeration to human-readable string
    // Used for status display and system logging
    switch (sprayMode) {
        case WaterSprayMode::OFF: 
            return "OFF";           // No water spray active
        case WaterSprayMode::LIGHT_SPRAY: 
            return "LIGHT SPRAY";   // Light spray for dust removal
        case WaterSprayMode::HEAVY_SPRAY: 
            return "HEAVY SPRAY";   // Heavy spray for thorough cleaning
        default: 
            return "UNKNOWN";       // Fallback for invalid enum values
    }
}