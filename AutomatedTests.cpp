/**
 * @file AutomatedTests.cpp
 * @brief Comprehensive unit test suite for the Rain-Sensing Wiper System
 * @author Rain-Sensing Wiper System Team
 * @date 2024
 * 
 * This file contains a complete unit test suite that validates all functionality
 * of the Rain-Sensing Wiper System using assert-based testing methodology.
 * The tests cover normal operation, edge cases, error conditions, and integration
 * scenarios to ensure system reliability and correctness.
 * 
 * Test Categories:
 * - System Initialization
 * - Rain Detection Logic
 * - Manual Mode Operations
 * - Water Spray Integration
 * - Automatic Mode Operation
 * - Turn-Off Delay Mechanism
 * - Sudden Rain Burst Response
 * - Sensor Failure Handling
 * - Boundary Conditions
 * - Utility Functions
 */

#include <iostream>
#include <string>
#include <cassert>
#include <chrono>
#include <windows.h>

#include "WindshieldWiperController.h"
#include "RainSensor.h"
#include "WiperEnums.h"
#include "ColorUtilities.h"

/**
 * @brief Comprehensive unit test suite for system validation
 * 
 * The UnitTestSuite class implements rigorous testing of all system components
 * using assert-based validation. Each test method focuses on a specific aspect
 * of system functionality, ensuring complete coverage and reliable operation.
 * 
 * The test suite uses assertion-based testing where any failure immediately
 * terminates execution, providing clear indication of the specific failure point.
 * This approach ensures that all tests must pass for the system to be considered
 * ready for deployment.
 */
class UnitTestSuite {
private:
    void printTestHeader(const std::string& testName) {
        std::cout << "\nTesting: " << testName << std::endl;
        std::cout << std::string(50, '-') << std::endl;
    }

    void testSystemInitialization() {
        printTestHeader("System Initialization");
        
        WindshieldWiperController controller;
        
        // Test initial state
        assert(controller.getCurrentWiperSpeed() == WindshieldWiperSpeed::OFF);
        assert(controller.getCurrentOperatingMode() == OperatingMode::AUTOMATIC);
        assert(controller.getCurrentWaterSprayMode() == WaterSprayMode::OFF);
        assert(!controller.isWaitingToTurnOffWipers());
        assert(controller.getRemainingTurnOffSeconds() == 0);
        
        std::cout << "PASS: System initializes correctly" << std::endl;
    }

    void testLightPercentageMapping() {
        printTestHeader("Light Percentage to Wiper Speed Mapping");
        
        WindshieldWiperController controller;
        
        // Test 90-100% range maps to OFF
        assert(controller.mapLightPercentageToWiperSpeed(100.0) == WindshieldWiperSpeed::OFF);
        assert(controller.mapLightPercentageToWiperSpeed(95.0) == WindshieldWiperSpeed::OFF);
        assert(controller.mapLightPercentageToWiperSpeed(90.0) == WindshieldWiperSpeed::OFF);
        
        // Test 50-89% range maps to LOW
        assert(controller.mapLightPercentageToWiperSpeed(89.9) == WindshieldWiperSpeed::LOW);
        assert(controller.mapLightPercentageToWiperSpeed(75.0) == WindshieldWiperSpeed::LOW);
        assert(controller.mapLightPercentageToWiperSpeed(50.0) == WindshieldWiperSpeed::LOW);
        
        // Test 20-49% range maps to MEDIUM
        assert(controller.mapLightPercentageToWiperSpeed(49.9) == WindshieldWiperSpeed::MEDIUM);
        assert(controller.mapLightPercentageToWiperSpeed(35.0) == WindshieldWiperSpeed::MEDIUM);
        assert(controller.mapLightPercentageToWiperSpeed(20.0) == WindshieldWiperSpeed::MEDIUM);
        
        // Test 0-19% range maps to HIGH
        assert(controller.mapLightPercentageToWiperSpeed(19.9) == WindshieldWiperSpeed::HIGH);
        assert(controller.mapLightPercentageToWiperSpeed(10.0) == WindshieldWiperSpeed::HIGH);
        assert(controller.mapLightPercentageToWiperSpeed(0.0) == WindshieldWiperSpeed::HIGH);
        
        std::cout << "PASS: Light percentage mapping works correctly" << std::endl;
    }

    void testManualModeOperations() {
        printTestHeader("Manual Mode Operations");
        
        WindshieldWiperController controller;
        
        // Test mode switching
        controller.setOperatingMode(OperatingMode::MANUAL);
        assert(controller.getCurrentOperatingMode() == OperatingMode::MANUAL);
        
        // Test manual wiper speed control
        controller.setWiperSpeed(WindshieldWiperSpeed::LOW);
        assert(controller.getCurrentWiperSpeed() == WindshieldWiperSpeed::LOW);
        
        controller.setWiperSpeed(WindshieldWiperSpeed::MEDIUM);
        assert(controller.getCurrentWiperSpeed() == WindshieldWiperSpeed::MEDIUM);
        
        controller.setWiperSpeed(WindshieldWiperSpeed::HIGH);
        assert(controller.getCurrentWiperSpeed() == WindshieldWiperSpeed::HIGH);
        
        controller.setWiperSpeed(WindshieldWiperSpeed::OFF);
        assert(controller.getCurrentWiperSpeed() == WindshieldWiperSpeed::OFF);
        
        // Test water spray mode control
        controller.setWaterSprayMode(WaterSprayMode::LIGHT_SPRAY);
        assert(controller.getCurrentWaterSprayMode() == WaterSprayMode::LIGHT_SPRAY);
        
        controller.setWaterSprayMode(WaterSprayMode::HEAVY_SPRAY);
        assert(controller.getCurrentWaterSprayMode() == WaterSprayMode::HEAVY_SPRAY);
        
        controller.setWaterSprayMode(WaterSprayMode::OFF);
        assert(controller.getCurrentWaterSprayMode() == WaterSprayMode::OFF);
        
        std::cout << "PASS: Manual mode operations work correctly" << std::endl;
    }

    void testWaterSprayWithWiper() {
        printTestHeader("Water Spray with Wiper Activation");
        
        WindshieldWiperController controller;
        controller.setOperatingMode(OperatingMode::MANUAL);
        
        // Test light spray activation
        controller.activateWaterSprayWithWiper(WaterSprayMode::LIGHT_SPRAY);
        assert(controller.getCurrentWaterSprayMode() == WaterSprayMode::LIGHT_SPRAY);
        assert(controller.getCurrentWiperSpeed() == WindshieldWiperSpeed::LOW);
        
        // Test heavy spray activation
        controller.activateWaterSprayWithWiper(WaterSprayMode::HEAVY_SPRAY);
        assert(controller.getCurrentWaterSprayMode() == WaterSprayMode::HEAVY_SPRAY);
        assert(controller.getCurrentWiperSpeed() == WindshieldWiperSpeed::MEDIUM);
        
        std::cout << "PASS: Water spray with wiper activation works correctly" << std::endl;
    }

    void testAutomaticModeBasicOperation() {
        printTestHeader("Automatic Mode Basic Operation");
        
        WindshieldWiperController controller;
        RainSensor::SensorReadingData sensorData;
        sensorData.isValidReading = true;
        sensorData.isSuddenRainBurst = false;
        
        // Test medium rain response
        sensorData.lightPercentage = 30.0;
        controller.processAutomaticModeOperation(sensorData);
        assert(controller.getCurrentWiperSpeed() == WindshieldWiperSpeed::MEDIUM);
        assert(!controller.isWaitingToTurnOffWipers());
        
        // Test light rain response
        sensorData.lightPercentage = 70.0;
        controller.processAutomaticModeOperation(sensorData);
        assert(controller.getCurrentWiperSpeed() == WindshieldWiperSpeed::LOW);
        assert(!controller.isWaitingToTurnOffWipers());
        
        // Test heavy rain response
        sensorData.lightPercentage = 10.0;
        controller.processAutomaticModeOperation(sensorData);
        assert(controller.getCurrentWiperSpeed() == WindshieldWiperSpeed::HIGH);
        assert(!controller.isWaitingToTurnOffWipers());
        
        std::cout << "PASS: Automatic mode basic operation works correctly" << std::endl;
    }

    void testTurnOffDelayMechanism() {
        printTestHeader("Turn-Off Delay Mechanism");
        
        WindshieldWiperController controller;
        RainSensor::SensorReadingData sensorData;
        sensorData.isValidReading = true;
        sensorData.isSuddenRainBurst = false;
        
        // Start with wipers running
        sensorData.lightPercentage = 30.0;
        controller.processAutomaticModeOperation(sensorData);
        assert(controller.getCurrentWiperSpeed() == WindshieldWiperSpeed::MEDIUM);
        
        // Move to dry conditions - should start countdown
        sensorData.lightPercentage = 95.0;
        controller.processAutomaticModeOperation(sensorData);
        assert(controller.getCurrentWiperSpeed() == WindshieldWiperSpeed::LOW);
        assert(controller.isWaitingToTurnOffWipers());
        assert(controller.getRemainingTurnOffSeconds() > 0);
        
        // Rain returns - should cancel countdown
        sensorData.lightPercentage = 25.0;
        controller.processAutomaticModeOperation(sensorData);
        assert(controller.getCurrentWiperSpeed() == WindshieldWiperSpeed::MEDIUM);
        assert(!controller.isWaitingToTurnOffWipers());
        assert(controller.getRemainingTurnOffSeconds() == 0);
        
        std::cout << "PASS: Turn-off delay mechanism works correctly" << std::endl;
    }

    void testSuddenRainBurstResponse() {
        printTestHeader("Sudden Rain Burst Response");
        
        WindshieldWiperController controller;
        RainSensor::SensorReadingData sensorData;
        sensorData.isValidReading = true;
        
        // Test sudden burst with heavy rain (should trigger HIGH)
        sensorData.lightPercentage = 15.0;
        sensorData.isSuddenRainBurst = true;
        controller.processAutomaticModeOperation(sensorData);
        assert(controller.getCurrentWiperSpeed() == WindshieldWiperSpeed::HIGH);
        assert(!controller.isWaitingToTurnOffWipers());
        
        // Reset controller
        controller.setWiperSpeed(WindshieldWiperSpeed::LOW);
        
        // Test sudden burst with medium rain (should follow normal mapping)
        sensorData.lightPercentage = 25.0;
        sensorData.isSuddenRainBurst = true;
        controller.processAutomaticModeOperation(sensorData);
        assert(controller.getCurrentWiperSpeed() == WindshieldWiperSpeed::MEDIUM);
        
        // Test boundary condition (19.9% should trigger HIGH)
        sensorData.lightPercentage = 19.9;
        sensorData.isSuddenRainBurst = true;
        controller.processAutomaticModeOperation(sensorData);
        assert(controller.getCurrentWiperSpeed() == WindshieldWiperSpeed::HIGH);
        
        // Test boundary condition (20.0% should not trigger HIGH)
        controller.setWiperSpeed(WindshieldWiperSpeed::LOW);
        sensorData.lightPercentage = 20.0;
        sensorData.isSuddenRainBurst = true;
        controller.processAutomaticModeOperation(sensorData);
        assert(controller.getCurrentWiperSpeed() == WindshieldWiperSpeed::MEDIUM);
        
        std::cout << "PASS: Sudden rain burst response works correctly" << std::endl;
    }

    void testSensorFailureHandling() {
        printTestHeader("Sensor Failure Handling");
        
        WindshieldWiperController controller;
        RainSensor::SensorReadingData invalidData;
        invalidData.isValidReading = false;
        invalidData.lightPercentage = -1.0;
        invalidData.isSuddenRainBurst = false;
        
        // Test sensor failure response
        controller.processAutomaticModeOperation(invalidData);
        assert(controller.getCurrentWiperSpeed() == WindshieldWiperSpeed::LOW);
        assert(!controller.isWaitingToTurnOffWipers());
        
        std::cout << "PASS: Sensor failure handling works correctly" << std::endl;
    }

    void testBoundaryConditions() {
        printTestHeader("Boundary Conditions");
        
        WindshieldWiperController controller;
        
        // Test exact boundary values
        assert(controller.mapLightPercentageToWiperSpeed(90.0) == WindshieldWiperSpeed::OFF);
        assert(controller.mapLightPercentageToWiperSpeed(89.9) == WindshieldWiperSpeed::LOW);
        assert(controller.mapLightPercentageToWiperSpeed(50.0) == WindshieldWiperSpeed::LOW);
        assert(controller.mapLightPercentageToWiperSpeed(49.9) == WindshieldWiperSpeed::MEDIUM);
        assert(controller.mapLightPercentageToWiperSpeed(20.0) == WindshieldWiperSpeed::MEDIUM);
        assert(controller.mapLightPercentageToWiperSpeed(19.9) == WindshieldWiperSpeed::HIGH);
        
        // Test extreme values
        assert(controller.mapLightPercentageToWiperSpeed(0.0) == WindshieldWiperSpeed::HIGH);
        assert(controller.mapLightPercentageToWiperSpeed(100.0) == WindshieldWiperSpeed::OFF);
        
        std::cout << "PASS: Boundary conditions work correctly" << std::endl;
    }

    void testEnumConversions() {
        printTestHeader("Enum String Conversions");
        
        // Test wiper speed conversions
        assert(convertWiperSpeedToString(WindshieldWiperSpeed::OFF) == "OFF");
        assert(convertWiperSpeedToString(WindshieldWiperSpeed::LOW) == "LOW");
        assert(convertWiperSpeedToString(WindshieldWiperSpeed::MEDIUM) == "MEDIUM");
        assert(convertWiperSpeedToString(WindshieldWiperSpeed::HIGH) == "HIGH");
        
        // Test spray mode conversions
        assert(convertSprayModeToString(WaterSprayMode::OFF) == "OFF");
        assert(convertSprayModeToString(WaterSprayMode::LIGHT_SPRAY) == "LIGHT SPRAY");
        assert(convertSprayModeToString(WaterSprayMode::HEAVY_SPRAY) == "HEAVY SPRAY");
        
        // Test enum equality
        assert(OperatingMode::AUTOMATIC == OperatingMode::AUTOMATIC);
        assert(OperatingMode::MANUAL == OperatingMode::MANUAL);
        assert(OperatingMode::AUTOMATIC != OperatingMode::MANUAL);
        
        std::cout << "PASS: Enum conversions work correctly" << std::endl;
    }

public:
    void runAllTests() {
        std::cout << "Rain-Sensing Wiper System - Unit Test Suite" << std::endl;
        std::cout << std::string(60, '=') << std::endl;
        
        testSystemInitialization();
        testLightPercentageMapping();
        testManualModeOperations();
        testWaterSprayWithWiper();
        testAutomaticModeBasicOperation();
        testTurnOffDelayMechanism();
        testSuddenRainBurstResponse();
        testSensorFailureHandling();
        testBoundaryConditions();
        testEnumConversions();
        
        std::cout << "\n" << std::string(60, '=') << std::endl;
        std::cout << "ALL UNIT TESTS PASSED SUCCESSFULLY" << std::endl;
        std::cout << "Rain-Sensing Wiper System is functioning correctly" << std::endl;
        std::cout << std::string(60, '=') << std::endl;
    }
};

int main() {
    UnitTestSuite testSuite;
    testSuite.runAllTests();
    return 0;
}