#ifndef WIPER_SYSTEM_MANAGER_H
#define WIPER_SYSTEM_MANAGER_H

#include "RainSensor.h"
#include "WindshieldWiperController.h"
#include "ColorUtilities.h"
#include "WiperEnums.h"
#include <string>
#include <chrono>

/**
 * @file WiperSystemManager.h
 * @brief System orchestration and user interface management for Rain-Sensing Wiper System
 * @author Rain-Sensing Wiper System Team
 * @date 2024
 */

/**
 * @brief High-level system manager that orchestrates all wiper system components
 * 
 * The WiperSystemManager class serves as the main coordinator for the entire
 * rain-sensing wiper system. It manages the interaction between the rain sensor,
 * wiper controller, and user interface, providing a cohesive system experience.
 * 
 * Key responsibilities include:
 * - System initialization and configuration
 * - Real-time sensor data processing and display
 * - User input handling and validation
 * - System status monitoring and logging
 * - Color-coded console output for enhanced user experience
 * - Graceful system shutdown and error handling
 * 
 * The manager implements a main event loop that continuously monitors sensor
 * data, processes user input, and updates the display with current system status.
 */
class WiperSystemManager {
private:
    RainSensor rainDetectionSensor;        ///< Rain sensor instance for weather detection
    WindshieldWiperController wiperController;  ///< Wiper controller for system logic
    bool isSystemRunning;                  ///< Flag to control main system loop

    /**
     * @brief Formats current system time for display purposes
     * 
     * Creates a human-readable timestamp in HH:MM:SS format for use in
     * system status displays and event logging.
     * 
     * @return std::string Current time formatted as "HH:MM:SS"
     * @note Uses local system time
     */
    std::string getCurrentTimeString();

    /**
     * @brief Logs system events with timestamp for debugging and monitoring
     * 
     * Provides timestamped logging functionality for system events,
     * useful for debugging and system monitoring purposes.
     * 
     * @param eventMessage The event description to log
     * @pre eventMessage should be a descriptive string of the event
     * @post Event is logged with current timestamp
     */
    void logSystemEvent(const std::string& eventMessage);

    /**
     * @brief Displays comprehensive system status with color coding
     * 
     * Renders the current system status including sensor readings, wiper speed,
     * operating mode, and any active alerts. Uses color coding to enhance
     * readability and highlight important information.
     * 
     * Status display includes:
     * - Current timestamp
     * - Operating mode (MANUAL/AUTOMATIC)
     * - Sensor reading percentage
     * - Current wiper speed
     * - Water spray status (if active)
     * - Countdown timer (if active)
     * - Alert messages (if any)
     * 
     * @param sensorData Current sensor reading data with all flags
     * @param alertMessage Optional alert or status message to display
     * @pre sensorData should contain valid sensor information
     * @post System status is displayed on console with appropriate colors
     */
    void displaySystemStatus(const RainSensor::SensorReadingData& sensorData, const std::string& alertMessage = "");

    /**
     * @brief Displays comprehensive help information and control instructions
     * 
     * Shows detailed help information including all available commands,
     * operating modes, and system features. Provides user guidance for
     * effective system operation.
     * 
     * @post Help information is displayed on console
     */
    void displayHelpInformation();

    /**
     * @brief Handles initial operating mode selection during system startup
     * 
     * Presents user with operating mode options and validates selection.
     * Ensures proper system initialization based on user preference.
     * 
     * Available modes:
     * - MANUAL: Direct user control of all functions
     * - AUTOMATIC: Sensor-based automatic operation
     * 
     * @return OperatingMode The selected operating mode
     * @post Valid operating mode is selected and confirmed
     * @note Continues prompting until valid selection is made
     */
    OperatingMode selectInitialOperatingMode();

    /**
     * @brief Handles manual wiper speed selection for manual mode initialization
     * 
     * Prompts user to select initial wiper speed when starting in manual mode.
     * Validates input and sets the controller to the selected speed.
     * 
     * Available speeds:
     * - 0: OFF
     * - 1: LOW
     * - 2: MEDIUM
     * - 3: HIGH
     * 
     * @pre System must be in manual mode
     * @post Wiper speed is set according to user selection
     * @note Continues prompting until valid selection is made
     */
    void selectManualWiperSpeed();

    /**
     * @brief Processes user keyboard input and executes corresponding actions
     * 
     * Handles all user input including mode switching, manual controls,
     * and system commands. Validates input and provides appropriate feedback.
     * 
     * Supported commands:
     * - 'q'/'Q': Quit system
     * - 'm'/'M': Switch to manual mode
     * - 'a'/'A': Switch to automatic mode
     * - '0'-'3': Set wiper speed (manual mode only)
     * - 's': Toggle light spray (manual mode only)
     * - 'S': Toggle heavy spray (manual mode only)
     * - 'x': Turn off spray (manual mode only)
     * 
     * @return bool True if input was processed successfully, false for quit command
     * @post Appropriate system action is executed based on input
     * @note Invalid inputs are ignored with optional feedback
     */
    bool processUserInput();

public:
    /**
     * @brief Constructs WiperSystemManager with initialized components
     * 
     * Initializes all system components in their default states:
     * - Rain sensor ready for readings
     * - Wiper controller in default configuration
     * - System running flag set to false (until initialization)
     */
    WiperSystemManager();

    /**
     * @brief Initializes the complete wiper system for operation
     * 
     * Performs comprehensive system initialization including:
     * - Welcome message and system information display
     * - Operating mode selection
     * - Initial configuration based on selected mode
     * - System readiness verification
     * 
     * @post System is fully initialized and ready for main operation loop
     * @post All components are configured according to user preferences
     */
    void initializeSystem();

    /**
     * @brief Executes the main system operation loop
     * 
     * Runs the primary system loop that continuously:
     * - Reads sensor data
     * - Processes automatic mode logic (if enabled)
     * - Updates system display
     * - Handles user input
     * - Manages system timing and responsiveness
     * 
     * The loop continues until the user requests system shutdown or
     * an unrecoverable error occurs.
     * 
     * @pre System must be initialized via initializeSystem()
     * @post System runs until user termination or error
     * @note Loop includes appropriate delays for system responsiveness
     */
    void runSystem();
};

#endif // WIPER_SYSTEM_MANAGER_H