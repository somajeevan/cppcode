/**
 * @file WindshieldWiperController.cpp
 * @brief Implementation of the core wiper control logic with advanced timing features
 * @author Rain-Sensing Wiper System Team
 * @date 2024
 */

#include "WindshieldWiperController.h"

WindshieldWiperController::WindshieldWiperController() 
    : currentWiperSpeed(WindshieldWiperSpeed::OFF), 
      currentOperatingMode(OperatingMode::AUTOMATIC),
      currentWaterSprayMode(WaterSprayMode::OFF),
      isWaitingToTurnOff(false) {
}

WindshieldWiperSpeed WindshieldWiperController::mapLightPercentageToWiperSpeed(double lightPercentage) {
    // Intelligent 4-tier rain detection mapping
    // Lower light percentages indicate heavier rain (more water droplets blocking light)
    
    if (lightPercentage >= 90.0) {
        return WindshieldWiperSpeed::OFF;     // 90-100%: Dry conditions, no wipers needed
    } else if (lightPercentage >= 50.0) {
        return WindshieldWiperSpeed::LOW;     // 50-89%: Light rain, gentle wiping
    } else if (lightPercentage >= 20.0) {
        return WindshieldWiperSpeed::MEDIUM;  // 20-49%: Moderate rain, regular wiping
    } else {
        return WindshieldWiperSpeed::HIGH;    // 0-19%: Heavy rain, fast wiping required
    }
}

void WindshieldWiperController::setWiperSpeed(WindshieldWiperSpeed newWiperSpeed) {
    currentWiperSpeed = newWiperSpeed;
}

WindshieldWiperSpeed WindshieldWiperController::getCurrentWiperSpeed() const {
    return currentWiperSpeed;
}

void WindshieldWiperController::setOperatingMode(OperatingMode newOperatingMode) {
    currentOperatingMode = newOperatingMode;
}

OperatingMode WindshieldWiperController::getCurrentOperatingMode() const {
    return currentOperatingMode;
}

void WindshieldWiperController::setWaterSprayMode(WaterSprayMode newSprayMode) {
    currentWaterSprayMode = newSprayMode;
}

WaterSprayMode WindshieldWiperController::getCurrentWaterSprayMode() const {
    return currentWaterSprayMode;
}

void WindshieldWiperController::activateWaterSprayWithWiper(WaterSprayMode sprayMode) {
    // Set spray mode and activate wipers for dew removal
    currentWaterSprayMode = sprayMode;
    
    // For dew removal, use appropriate wiper speed based on spray intensity
    if (sprayMode == WaterSprayMode::LIGHT_SPRAY) {
        currentWiperSpeed = WindshieldWiperSpeed::LOW;
    } else if (sprayMode == WaterSprayMode::HEAVY_SPRAY) {
        currentWiperSpeed = WindshieldWiperSpeed::MEDIUM;
    }
}

void WindshieldWiperController::processAutomaticModeOperation(const RainSensor::SensorReadingData& sensorData) {
    // Store current manual spray setting to preserve user choice
    WaterSprayMode userSprayMode = currentWaterSprayMode;
    
    if (!sensorData.isValidReading) {
        // Sensor failure - set to LOW speed as safety measure
        currentWiperSpeed = WindshieldWiperSpeed::LOW;
        isWaitingToTurnOff = false; // Cancel any pending turn-off
        // Keep user's spray setting in sensor failure
        return;
    }

    if (sensorData.isSuddenRainBurst && sensorData.lightPercentage < 20.0) {
        // Sudden rain burst detected with sensor below 20% - immediately set to HIGH speed
        currentWiperSpeed = WindshieldWiperSpeed::HIGH;
        isWaitingToTurnOff = false; // Cancel any pending turn-off
        // Keep user's spray setting during rain burst
        currentWaterSprayMode = userSprayMode;
    } else {
        // Normal operation - map light percentage to appropriate wiper speed
        WindshieldWiperSpeed targetSpeed = mapLightPercentageToWiperSpeed(sensorData.lightPercentage);
        
        // Check if sensor is in 90-100% range and wipers are currently on
        if (sensorData.lightPercentage >= 90.0 && currentWiperSpeed != WindshieldWiperSpeed::OFF) {
            // Set to LOW speed when sensor reaches 90%+
            if (currentWiperSpeed != WindshieldWiperSpeed::LOW) {
                currentWiperSpeed = WindshieldWiperSpeed::LOW;
            }
            
            // Start countdown if not already started
            if (!isWaitingToTurnOff) {
                isWaitingToTurnOff = true;
                turnOffStartTime = std::chrono::steady_clock::now();
            } else {
                // Check if 10 seconds have passed
                auto currentTime = std::chrono::steady_clock::now();
                auto elapsedTime = std::chrono::duration_cast<std::chrono::milliseconds>(currentTime - turnOffStartTime);
                
                if (elapsedTime.count() >= (TURN_OFF_DELAY_SECONDS * 1000)) {
                    // 10 seconds have passed, turn OFF
                    currentWiperSpeed = WindshieldWiperSpeed::OFF;
                    isWaitingToTurnOff = false;
                }
                // Continue countdown if time hasn't elapsed
            }
        } else if (sensorData.lightPercentage >= 80.0 && sensorData.lightPercentage < 90.0 && currentWiperSpeed != WindshieldWiperSpeed::OFF) {
            // Sensor is 80-89%, set to LOW immediately (no delay needed)
            currentWiperSpeed = WindshieldWiperSpeed::LOW;
            isWaitingToTurnOff = false;
        } else if (sensorData.lightPercentage < 80.0) {
            // Sensor dropped below 80%, cancel turn-off delay and set new speed immediately
            currentWiperSpeed = targetSpeed;
            isWaitingToTurnOff = false;
        } else {
            // Other conditions (sensor ≥80% and wipers already OFF, etc.)
            currentWiperSpeed = targetSpeed;
            isWaitingToTurnOff = false;
        }
        
        // Preserve user's manual spray setting (no automatic dew handling)
        currentWaterSprayMode = userSprayMode;
    }
}

bool WindshieldWiperController::isWaitingToTurnOffWipers() const {
    return isWaitingToTurnOff;
}

int WindshieldWiperController::getRemainingTurnOffSeconds() const {
    if (!isWaitingToTurnOff) {
        return 0;
    }
    
    auto currentTime = std::chrono::steady_clock::now();
    auto elapsedTime = std::chrono::duration_cast<std::chrono::milliseconds>(currentTime - turnOffStartTime);
    
    // Calculate remaining time more precisely
    int totalElapsedMs = static_cast<int>(elapsedTime.count());
    int remainingMs = (TURN_OFF_DELAY_SECONDS * 1000) - totalElapsedMs;
    
    // Convert to seconds, rounding up (so it shows 1s until the very last moment)
    int remainingSeconds = (remainingMs + 999) / 1000;  // This rounds up
    
    return (remainingSeconds > 0) ? remainingSeconds : 0;
}