#ifndef WIPER_ENUMS_H
#define WIPER_ENUMS_H

#include <string>

/**
 * @file WiperEnums.h
 * @brief Enumerations and utility functions for the Rain-Sensing Wiper System
 * @author Rain-Sensing Wiper System Team
 * @date 2024
 */

/**
 * @brief Enumeration for windshield wiper speed levels
 * 
 * Defines the different operational speeds for the windshield wipers.
 * Values are explicitly assigned to ensure consistent behavior across
 * different compilation environments.
 */
enum class WindshieldWiperSpeed {
    OFF = 0,     ///< Wipers are completely stopped
    LOW = 1,     ///< Low speed operation for light rain
    MEDIUM = 2,  ///< Medium speed operation for moderate rain
    HIGH = 3     ///< High speed operation for heavy rain
};

/**
 * @brief Enumeration for system operating modes
 * 
 * Defines the two primary modes of operation for the wiper system.
 * Manual mode allows direct user control, while automatic mode
 * uses sensor data to control wiper operation.
 */
enum class OperatingMode {
    MANUAL,     ///< User has direct control over wiper operations
    AUTOMATIC   ///< System automatically controls wipers based on rain sensor
};

/**
 * @brief Enumeration for water spray system modes
 * 
 * Defines the different spray intensities available for windshield cleaning.
 * Spray modes can be combined with wiper operation for effective cleaning.
 */
enum class WaterSprayMode {
    OFF,          ///< No water spray active
    LIGHT_SPRAY,  ///< Light spray for dust removal and light cleaning
    HEAVY_SPRAY   ///< Heavy spray for thorough windshield cleaning
};

/**
 * @brief Convert WindshieldWiperSpeed enumeration to human-readable string
 * 
 * Utility function to convert wiper speed enumeration values to their
 * corresponding string representations for display and logging purposes.
 * 
 * @param wiperSpeed The wiper speed enumeration value to convert
 * @return std::string Human-readable string representation of the wiper speed
 * @retval "OFF" When wiperSpeed is WindshieldWiperSpeed::OFF
 * @retval "LOW" When wiperSpeed is WindshieldWiperSpeed::LOW
 * @retval "MEDIUM" When wiperSpeed is WindshieldWiperSpeed::MEDIUM
 * @retval "HIGH" When wiperSpeed is WindshieldWiperSpeed::HIGH
 */
std::string convertWiperSpeedToString(WindshieldWiperSpeed wiperSpeed);

/**
 * @brief Convert WaterSprayMode enumeration to human-readable string
 * 
 * Utility function to convert spray mode enumeration values to their
 * corresponding string representations for display and logging purposes.
 * 
 * @param sprayMode The spray mode enumeration value to convert
 * @return std::string Human-readable string representation of the spray mode
 * @retval "OFF" When sprayMode is WaterSprayMode::OFF
 * @retval "LIGHT SPRAY" When sprayMode is WaterSprayMode::LIGHT_SPRAY
 * @retval "HEAVY SPRAY" When sprayMode is WaterSprayMode::HEAVY_SPRAY
 */
std::string convertSprayModeToString(WaterSprayMode sprayMode);

#endif // WIPER_ENUMS_H