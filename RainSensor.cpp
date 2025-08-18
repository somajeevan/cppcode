/**
 * @file RainSensor.cpp
 * @brief Implementation of realistic rain sensor simulation with failure modes
 * @author Rain-Sensing Wiper System Team
 * @date 2024
 */

#include "RainSensor.h"

RainSensor::RainSensor() 
    : randomNumberGenerator(static_cast<std::mt19937::result_type>(std::chrono::steady_clock::now().time_since_epoch().count())),
      lightPercentageDistribution(0.0, 100.0),
      sensorFailureDistribution(0.0, 1.0),
      dewLevelDistribution(0.0, 100.0),
      previousSensorReading(95.0),  // Start with dry conditions
      isSensorInFailureState(false) {
}

RainSensor::SensorReadingData RainSensor::readSensorData() {
    SensorReadingData currentSensorData;
    
    // Simulate realistic sensor failure conditions (approximately 1% probability)
    // This tests the system's ability to handle sensor malfunctions gracefully
    if (sensorFailureDistribution(randomNumberGenerator) < 0.01) {
        isSensorInFailureState = true;
    }

    // Handle sensor failure state - return invalid data to trigger safety mode
    if (isSensorInFailureState) {
        currentSensorData.lightPercentage = -1.0;  // Invalid reading indicator
        currentSensorData.isValidReading = false;
        currentSensorData.isSuddenRainBurst = false;
        return currentSensorData;
    }

    // Generate realistic sensor reading (0-100% light transmission)
    // Lower values indicate more rain (water droplets blocking light)
    double currentSensorReading = lightPercentageDistribution(randomNumberGenerator);
    
    // Detect sudden rain burst conditions
    // A drop of more than 30% in light transmission indicates sudden heavy rain
    // This triggers emergency high-speed wiper response for safety
    currentSensorData.isSuddenRainBurst = (previousSensorReading - currentSensorReading) > 30.0;
    
    // Set sensor data with validation
    currentSensorData.lightPercentage = currentSensorReading;
    currentSensorData.isValidReading = (currentSensorReading >= 0.0 && currentSensorReading <= 100.0);
    
    // Store current reading for next burst detection comparison
    previousSensorReading = currentSensorReading;
    
    return currentSensorData;
}

void RainSensor::resetSensorFailureState() {
    // Reset sensor to normal operation - simulates sensor recovery or replacement
    isSensorInFailureState = false;
}