#ifndef WINDSHIELD_WIPER_CONTROLLER_H
#define WINDSHIELD_WIPER_CONTROLLER_H

#include "WiperEnums.h"
#include "RainSensor.h"
#include <chrono>

/**
 * @file WindshieldWiperController.h
 * @brief Core wiper control logic with advanced timing and automatic operation
 * @author Rain-Sensing Wiper System Team
 * @date 2024
 */

/**
 * @brief Central controller for windshield wiper system with intelligent automation
 * 
 * The WindshieldWiperController class implements the core logic for an intelligent
 * windshield wiper system. It provides both manual control and automatic operation
 * based on rain sensor data, including advanced features such as:
 * 
 * - Intelligent rain detection with 4-tier speed mapping
 * - 10-second turn-off delay to prevent premature shutdown
 * - Sudden rain burst detection for emergency response
 * - Water spray system integration with automatic wiper activation
 * - Precise countdown timing using high-resolution clocks
 * 
 * The controller uses a sophisticated mapping algorithm that translates light
 * transmission percentages to appropriate wiper speeds, with special handling
 * for edge cases and sensor failures.
 */
class WindshieldWiperController {
private:
    WindshieldWiperSpeed currentWiperSpeed;    ///< Current wiper speed setting
    OperatingMode currentOperatingMode;        ///< Current operating mode (manual/automatic)
    WaterSprayMode currentWaterSprayMode;      ///< Current water spray mode
    
    // Advanced timing mechanism for intelligent turn-off delay
    bool isWaitingToTurnOff;                   ///< Flag indicating countdown is active
    std::chrono::steady_clock::time_point turnOffStartTime;  ///< Timestamp when countdown started
    static const int TURN_OFF_DELAY_SECONDS = 10;  ///< Duration of turn-off delay in seconds

public:
    /**
     * @brief Constructs WindshieldWiperController with default settings
     * 
     * Initializes the controller in a safe default state:
     * - Wipers OFF
     * - Automatic mode enabled
     * - No water spray active
     * - No countdown timer active
     */
    WindshieldWiperController();

    /**
     * @brief Maps light transmission percentage to appropriate wiper speed
     * 
     * Implements intelligent rain detection algorithm that translates sensor
     * light percentage readings to optimal wiper speeds:
     * 
     * - 90-100% light: OFF (dry conditions)
     * - 50-89% light: LOW (light rain)
     * - 20-49% light: MEDIUM (moderate rain)
     * - 0-19% light: HIGH (heavy rain)
     * 
     * @param lightPercentage Light transmission percentage from rain sensor (0-100%)
     * @return WindshieldWiperSpeed Optimal wiper speed for the given conditions
     * @pre lightPercentage should be between 0.0 and 100.0
     * @note Lower percentages indicate heavier rain (less light transmission)
     */
    WindshieldWiperSpeed mapLightPercentageToWiperSpeed(double lightPercentage);

    /**
     * @brief Sets the wiper speed directly (manual control)
     * 
     * @param newWiperSpeed The desired wiper speed
     * @post currentWiperSpeed is updated to newWiperSpeed
     */
    void setWiperSpeed(WindshieldWiperSpeed newWiperSpeed);

    /**
     * @brief Gets the current wiper speed
     * 
     * @return WindshieldWiperSpeed Current wiper speed setting
     */
    WindshieldWiperSpeed getCurrentWiperSpeed() const;

    /**
     * @brief Sets the system operating mode
     * 
     * @param newOperatingMode The desired operating mode (MANUAL or AUTOMATIC)
     * @post currentOperatingMode is updated to newOperatingMode
     */
    void setOperatingMode(OperatingMode newOperatingMode);

    /**
     * @brief Gets the current operating mode
     * 
     * @return OperatingMode Current operating mode (MANUAL or AUTOMATIC)
     */
    OperatingMode getCurrentOperatingMode() const;

    /**
     * @brief Sets the water spray mode
     * 
     * @param newSprayMode The desired water spray mode
     * @post currentWaterSprayMode is updated to newSprayMode
     */
    void setWaterSprayMode(WaterSprayMode newSprayMode);

    /**
     * @brief Gets the current water spray mode
     * 
     * @return WaterSprayMode Current water spray mode setting
     */
    WaterSprayMode getCurrentWaterSprayMode() const;

    /**
     * @brief Activates water spray with coordinated wiper operation
     * 
     * Automatically activates appropriate wiper speed when spray is engaged:
     * - LIGHT_SPRAY activates LOW wiper speed
     * - HEAVY_SPRAY activates MEDIUM wiper speed
     * 
     * This ensures effective windshield cleaning by coordinating spray and
     * wiper operations for optimal cleaning performance.
     * 
     * @param sprayMode The spray intensity to activate
     * @post currentWaterSprayMode is set to sprayMode
     * @post currentWiperSpeed is set to appropriate coordinated speed
     */
    void activateWaterSprayWithWiper(WaterSprayMode sprayMode);

    /**
     * @brief Processes automatic mode operation with advanced logic
     * 
     * Implements sophisticated automatic wiper control including:
     * - Intelligent speed mapping based on sensor data
     * - 10-second turn-off delay when conditions become dry (90%+ light)
     * - Countdown cancellation when rain returns
     * - Sudden rain burst detection (HIGH speed for <20% light)
     * - Sensor failure handling (LOW speed safety mode)
     * 
     * The algorithm prioritizes safety and user comfort by preventing
     * premature wiper shutdown while ensuring immediate response to
     * changing weather conditions.
     * 
     * @param sensorData Complete sensor reading data including validity flags
     * @pre sensorData should contain valid sensor reading information
     * @post Wiper speed and countdown state updated based on sensor data
     * @post Turn-off countdown managed according to current conditions
     */
    void processAutomaticModeOperation(const RainSensor::SensorReadingData& sensorData);

    /**
     * @brief Checks if the system is in turn-off countdown mode
     * 
     * @return bool True if countdown timer is active, false otherwise
     * @note Countdown is active when sensor reads 90%+ light and wipers are transitioning to OFF
     */
    bool isWaitingToTurnOffWipers() const;

    /**
     * @brief Gets remaining time before wipers turn off
     * 
     * Calculates precise remaining time in the turn-off countdown using
     * high-resolution timing. The countdown provides user feedback and
     * allows for cancellation if conditions change.
     * 
     * @return int Remaining seconds in countdown, or 0 if no countdown active
     * @note Uses ceiling calculation to show 1 second until the final moment
     * @note Returns 0 immediately when countdown is not active
     */
    int getRemainingTurnOffSeconds() const;
};

#endif // WINDSHIELD_WIPER_CONTROLLER_H