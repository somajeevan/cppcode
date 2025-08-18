#ifndef RAIN_SENSOR_H
#define RAIN_SENSOR_H

#include <random>
#include <chrono>

/**
 * @file RainSensor.h
 * @brief Rain detection sensor simulation for the Rain-Sensing Wiper System
 * @author Rain-Sensing Wiper System Team
 * @date 2024
 */

/**
 * @brief Simulates a realistic rain detection sensor with failure modes
 * 
 * The RainSensor class provides a comprehensive simulation of an automotive
 * rain sensor that measures light transmission through the windshield.
 * It includes realistic behaviors such as gradual changes, sudden rain bursts,
 * and sensor failure conditions to test system robustness.
 * 
 * The sensor operates on the principle that rain droplets on the windshield
 * reduce light transmission, with lower percentages indicating heavier rain.
 */
class RainSensor {
private:
    std::mt19937 randomNumberGenerator;                          ///< Mersenne Twister random number generator
    std::uniform_real_distribution<double> lightPercentageDistribution;  ///< Distribution for light percentage (0-100%)
    std::uniform_real_distribution<double> sensorFailureDistribution;    ///< Distribution for sensor failure simulation
    std::uniform_real_distribution<double> dewLevelDistribution;         ///< Distribution for dew level simulation
    double previousSensorReading;                                ///< Previous sensor reading for burst detection
    bool isSensorInFailureState;                                ///< Current sensor failure state

public:
    /**
     * @brief Constructs a RainSensor with initialized random number generators
     * 
     * Initializes the sensor with time-based seeding for realistic random
     * behavior. Sets up distributions for light percentage (0-100%),
     * sensor failure probability, and dew level detection.
     */
    RainSensor();

    /**
     * @brief Data structure containing complete sensor reading information
     * 
     * Encapsulates all sensor data including the primary light percentage
     * reading, validity flags, and special condition indicators.
     */
    struct SensorReadingData {
        double lightPercentage;    ///< Light transmission percentage (0-100%, lower = more rain)
        bool isValidReading;       ///< True if sensor is functioning properly
        bool isSuddenRainBurst;    ///< True if sudden rain burst detected (>30% drop)
        //bool isDewPresent;       ///< Reserved for future dew detection feature
        //double dewLevel;         ///< Reserved for future dew level measurement
    };

    /**
     * @brief Reads current sensor data with realistic behavior simulation
     * 
     * Simulates realistic sensor behavior including:
     * - Random light percentage readings (0-100%)
     * - Sensor failure conditions (approximately 1% probability)
     * - Sudden rain burst detection (>30% decrease from previous reading)
     * - Gradual changes to simulate realistic weather patterns
     * 
     * @return SensorReadingData Complete sensor reading with all flags and values
     * @note Lower light percentages indicate heavier rain conditions
     * @note Sensor failures are simulated randomly to test error handling
     */
    SensorReadingData readSensorData();

    /**
     * @brief Resets the sensor from failure state to normal operation
     * 
     * Clears the sensor failure flag, allowing the sensor to resume
     * normal operation. This simulates sensor recovery or replacement
     * in a real automotive system.
     * 
     * @post isSensorInFailureState is set to false
     * @post Subsequent readSensorData() calls will return valid readings
     */
    void resetSensorFailureState();
};

#endif // RAIN_SENSOR_H