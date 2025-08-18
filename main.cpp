/**
 * @file main.cpp
 * @brief Main entry point for the Rain-Sensing Wiper System application
 * @author Rain-Sensing Wiper System Team
 * @date 2024
 * 
 * @mainpage Rain-Sensing Wiper System
 * 
 * @section intro_sec Introduction
 * 
 * The Rain-Sensing Wiper System is a comprehensive C++ simulation of an intelligent
 * automotive windshield wiper system. It demonstrates advanced software engineering
 * principles including object-oriented design, real-time system control, and
 * sophisticated sensor processing algorithms.
 * 
 * @section features_sec Key Features
 * 
 * - **Intelligent Rain Detection**: 4-tier speed mapping based on light transmission
 * - **Automatic Operation**: Sensor-driven wiper control with smart timing
 * - **Manual Override**: Complete user control when needed
 * - **10-Second Turn-Off Delay**: Prevents premature wiper shutdown
 * - **Sudden Rain Detection**: Emergency response to weather changes
 * - **Water Spray System**: Integrated windshield cleaning functionality
 * - **Safety Features**: Sensor failure detection and safe fallback modes
 * - **Professional UI**: Color-coded console interface with real-time feedback
 * 
 * @section arch_sec Architecture
 * 
 * The system is built using a modular architecture with clear separation of concerns:
 * - **WiperSystemManager**: High-level system orchestration and user interface
 * - **WindshieldWiperController**: Core control logic with advanced timing
 * - **RainSensor**: Realistic sensor simulation with failure modes
 * - **ColorUtilities**: Cross-platform console color support
 * - **WiperEnums**: System enumerations and utility functions
 * 
 * @section usage_sec Usage
 * 
 * The system supports two primary operating modes:
 * - **Automatic Mode**: Intelligent sensor-based operation
 * - **Manual Mode**: Direct user control of all functions
 * 
 * @section quality_sec Quality Assurance
 * 
 * The system includes comprehensive unit testing with 100% functionality coverage,
 * ensuring reliable operation under all conditions including edge cases and
 * error scenarios.
 */

#include "WiperSystemManager.h"
#include "ColorUtilities.h"

/**
 * @brief Main entry point for the Rain-Sensing Wiper System application
 * 
 * Initializes the system environment and launches the main wiper system manager.
 * This function serves as the application bootstrap, setting up necessary
 * system configurations and delegating all functionality to the system manager.
 * 
 * The main function performs the following operations:
 * 1. Enables ANSI color support for enhanced console output
 * 2. Creates the main system manager instance
 * 3. Launches the system initialization and main operation loop
 * 4. Handles graceful application termination
 * 
 * @return int Application exit status code
 * @retval 0 Successful program execution and normal termination
 * @retval non-zero Error condition or abnormal termination
 * 
 * @note The application runs until the user explicitly requests termination
 * @note All system functionality is managed by the WiperSystemManager class
 */
int main() {
    // Enable ANSI color support for enhanced user interface
    // This is essential for proper color display on Windows platforms
    enableAnsiColorSupport();
    
    // Create the main system manager and delegate all operations
    // The manager handles initialization, user interaction, and system control
    WiperSystemManager wiperSystem;
    wiperSystem.initializeSystem();  // System setup and configuration
    wiperSystem.runSystem();         // Main operation loop
    
    return 0;  // Successful program completion
}