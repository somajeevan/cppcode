/**
 * @file WiperSystemManager.cpp
 * @brief Implementation of the system orchestration and user interface management
 * @author Rain-Sensing Wiper System Team
 * @date 2024
 */

#include "WiperSystemManager.h"

#include <iostream>
#include <iomanip>
#include <sstream>
#include <chrono>
#include <conio.h> // For _kbhit(), _getch()
#include <windows.h> // For Sleep, system("cls")

WiperSystemManager::WiperSystemManager() : isSystemRunning(true) {}

std::string WiperSystemManager::getCurrentTimeString() {
    auto currentTimePoint = std::chrono::system_clock::now();
    auto currentTimeValue = std::chrono::system_clock::to_time_t(currentTimePoint);
    auto timeStructure = *std::localtime(&currentTimeValue);
    std::ostringstream timeStringStream;
    timeStringStream << std::put_time(&timeStructure, "%H:%M:%S");
    return timeStringStream.str();
}

void WiperSystemManager::logSystemEvent(const std::string& eventMessage) {
    printColoredText("[" + getCurrentTimeString() + "] ", COLOR_CYAN);
    std::cout << eventMessage << std::endl;
}

void WiperSystemManager::displaySystemStatus(const RainSensor::SensorReadingData& sensorData, const std::string& alertMessage) {
    printColoredText("[" + getCurrentTimeString() + "] ", COLOR_CYAN);
    std::cout << "Mode: ";
    std::string modeColor = (wiperController.getCurrentOperatingMode() == OperatingMode::AUTOMATIC) ? COLOR_GREEN : COLOR_BLUE;
    std::string modeText = (wiperController.getCurrentOperatingMode() == OperatingMode::AUTOMATIC) ? "AUTO" : "MANUAL";
    printColoredText(modeText, modeColor);

    // Print sensor percentage only in AUTO mode
    if (wiperController.getCurrentOperatingMode() == OperatingMode::AUTOMATIC) {
        std::cout << " | Sensor: ";
        if (!sensorData.isValidReading) {
            printColoredText("ERROR - Switch to Manual Mode (Press 'm')", COLOR_RED);
        } else {
            printColoredText(std::to_string(static_cast<int>(sensorData.lightPercentage)) + "%", COLOR_WHITE);
        }
    }

    std::cout << " | Wiper: ";
    std::string wiperSpeedColor;
    switch (wiperController.getCurrentWiperSpeed()) {
        case WindshieldWiperSpeed::OFF: wiperSpeedColor = COLOR_GRAY; break;
        case WindshieldWiperSpeed::LOW: wiperSpeedColor = COLOR_GREEN; break;
        case WindshieldWiperSpeed::MEDIUM: wiperSpeedColor = COLOR_YELLOW; break;
        case WindshieldWiperSpeed::HIGH: wiperSpeedColor = COLOR_RED; break;
        default: wiperSpeedColor = COLOR_DEFAULT; break;
    }
    printColoredText(convertWiperSpeedToString(wiperController.getCurrentWiperSpeed()), wiperSpeedColor);

    // Show countdown in AUTO mode when waiting to turn off
    if (wiperController.getCurrentOperatingMode() == OperatingMode::AUTOMATIC && wiperController.isWaitingToTurnOffWipers()) {
        int remaining = wiperController.getRemainingTurnOffSeconds();
        std::cout << " | OFF in " << remaining << "s";
    }

    if (wiperController.getCurrentWaterSprayMode() != WaterSprayMode::OFF) {
        std::cout << " | Spray: ";
        std::string sprayColor = (wiperController.getCurrentWaterSprayMode() == WaterSprayMode::HEAVY_SPRAY) ? COLOR_BLUE : COLOR_CYAN;
        printColoredText(convertSprayModeToString(wiperController.getCurrentWaterSprayMode()), sprayColor);
    }

    if (sensorData.isSuddenRainBurst) {
        printColoredText(" (Sudden Rain Burst)", COLOR_RED);
    }

    if (!alertMessage.empty()) {
        printColoredText(" (" + alertMessage + ")", COLOR_RED);
    }
    std::cout << std::endl;
}

void WiperSystemManager::displayHelpInformation() {
    std::cout << "\n=== Rain-Sensing Wiper System ===" << std::endl;
    std::cout << "Commands:" << std::endl;
    std::cout << " m - Switch to Manual Mode" << std::endl;
    std::cout << " a - Switch to Auto Mode" << std::endl;
    std::cout << " q - Quit simulation" << std::endl;
    std::cout << "\nManual Mode only:" << std::endl;
    std::cout << " 0 - OFF" << std::endl;
    std::cout << " 1 - LOW speed" << std::endl;
    std::cout << " 2 - MEDIUM speed" << std::endl;
    std::cout << " 3 - HIGH speed" << std::endl;
    std::cout << "\nSpray Controls (available in both modes):" << std::endl;
    std::cout << " s - Toggle Light Spray" << std::endl;
    std::cout << " S - Toggle Heavy Spray" << std::endl;
    std::cout << " x - Turn OFF spray only" << std::endl;
    std::cout << "\nPress any key to continue..." << std::endl;
    _getch();
}

OperatingMode WiperSystemManager::selectInitialOperatingMode() {
    char userChoice;
    while (true) {
        printColoredText("\n=== Rain-Sensing Wiper System Initialization ===\n", COLOR_BLUE);
        std::cout << "Select operating mode:" << std::endl;
        printColoredText(" 1 - Manual Mode\n", COLOR_GREEN);
        printColoredText(" 2 - Auto Mode (Rain Sensing)\n", COLOR_GREEN);
        std::cout << "Enter your choice (1 or 2): ";
        userChoice = static_cast<char>(_getch());
        std::cout << userChoice << std::endl;
        if (userChoice == '1') {
            return OperatingMode::MANUAL;
        } else if (userChoice == '2') {
            return OperatingMode::AUTOMATIC;
        } else {
            std::cout << "Invalid choice. Please enter 1 or 2." << std::endl;
            Sleep(1000);
            system("cls");
        }
    }
}

void WiperSystemManager::selectManualWiperSpeed() {
    char userChoice;
    while (true) {
        printColoredText("\nManual Mode - Select wiper speed:\n", COLOR_BLUE);
        printColoredText(" 0 - OFF (Default)\n", COLOR_GREEN);
        printColoredText(" 1 - LOW speed\n", COLOR_GREEN);
        printColoredText(" 2 - MEDIUM speed\n", COLOR_GREEN);
        printColoredText(" 3 - HIGH speed\n", COLOR_GREEN);
        std::cout << "Enter your choice (0-3): ";
        userChoice = static_cast<char>(_getch());
        std::cout << userChoice << std::endl;
        switch (userChoice) {
            case '0':
                wiperController.setWiperSpeed(WindshieldWiperSpeed::OFF);
                wiperController.setWaterSprayMode(WaterSprayMode::OFF);
                logSystemEvent("Manual: Wiper set to OFF");
                return;
            case '1':
                wiperController.setWiperSpeed(WindshieldWiperSpeed::LOW);
                wiperController.setWaterSprayMode(WaterSprayMode::OFF);
                logSystemEvent("Manual: Wiper set to LOW");
                return;
            case '2':
                wiperController.setWiperSpeed(WindshieldWiperSpeed::MEDIUM);
                wiperController.setWaterSprayMode(WaterSprayMode::OFF);
                logSystemEvent("Manual: Wiper set to MEDIUM");
                return;
            case '3':
                wiperController.setWiperSpeed(WindshieldWiperSpeed::HIGH);
                wiperController.setWaterSprayMode(WaterSprayMode::OFF);
                logSystemEvent("Manual: Wiper set to HIGH");
                return;
            default:
                std::cout << "Invalid choice. Please enter 0, 1, 2, or 3." << std::endl;
                Sleep(1000);
                break;
        }
    }
}

bool WiperSystemManager::processUserInput() {
    if (_kbhit()) {
        char userInput = static_cast<char>(_getch());
        switch (userInput) {
            case 'm':
            case 'M':
                if (wiperController.getCurrentOperatingMode() == OperatingMode::MANUAL) {
                    logSystemEvent("Already in MANUAL mode.");
                } else {
                    wiperController.setOperatingMode(OperatingMode::MANUAL);
                    logSystemEvent("Switched to MANUAL mode.");
                    selectManualWiperSpeed();
                }
                return true;

            case 'a':
            case 'A':
                if (wiperController.getCurrentOperatingMode() == OperatingMode::AUTOMATIC) {
                    logSystemEvent("Already in AUTO mode.");
                } else {
                    wiperController.setOperatingMode(OperatingMode::AUTOMATIC);
                    wiperController.setWaterSprayMode(WaterSprayMode::OFF); // Clear spray when switching modes
                    rainDetectionSensor.resetSensorFailureState();
                    logSystemEvent("Switched to AUTO mode (spray cleared).");
                }
                return true;

            case 'q':
            case 'Q':
                isSystemRunning = false;
                return true;

            case '0':
                if (wiperController.getCurrentOperatingMode() == OperatingMode::MANUAL) {
                    if (wiperController.getCurrentWiperSpeed() == WindshieldWiperSpeed::OFF) {
                        logSystemEvent("Manual: Wiper already set to OFF.");
                    } else {
                        wiperController.setWiperSpeed(WindshieldWiperSpeed::OFF);
                        wiperController.setWaterSprayMode(WaterSprayMode::OFF);
                        logSystemEvent("Manual: Wiper set to OFF (spray cleared).");
                    }
                    return true;
                }
                break;

            case '1':
                if (wiperController.getCurrentOperatingMode() == OperatingMode::MANUAL) {
                    if (wiperController.getCurrentWiperSpeed() == WindshieldWiperSpeed::LOW) {
                        logSystemEvent("Manual: Wiper already set to LOW.");
                    } else {
                        wiperController.setWiperSpeed(WindshieldWiperSpeed::LOW);
                        logSystemEvent("Manual: Wiper set to LOW (spray preserved).");
                    }
                    return true;
                }
                break;

            case '2':
                if (wiperController.getCurrentOperatingMode() == OperatingMode::MANUAL) {
                    if (wiperController.getCurrentWiperSpeed() == WindshieldWiperSpeed::MEDIUM) {
                        logSystemEvent("Manual: Wiper already set to MEDIUM.");
                    } else {
                        wiperController.setWiperSpeed(WindshieldWiperSpeed::MEDIUM);
                        logSystemEvent("Manual: Wiper set to MEDIUM (spray preserved).");
                    }
                    return true;
                }
                break;

            case '3':
                if (wiperController.getCurrentOperatingMode() == OperatingMode::MANUAL) {
                    if (wiperController.getCurrentWiperSpeed() == WindshieldWiperSpeed::HIGH) {
                        logSystemEvent("Manual: Wiper already set to HIGH.");
                    } else {
                        wiperController.setWiperSpeed(WindshieldWiperSpeed::HIGH);
                        logSystemEvent("Manual: Wiper set to HIGH (spray preserved).");
                    }
                    return true;
                }
                break;

            case 's':
                if (wiperController.getCurrentWaterSprayMode() == WaterSprayMode::LIGHT_SPRAY) {
                    wiperController.setWaterSprayMode(WaterSprayMode::OFF);
                    logSystemEvent("Light spray turned OFF (wipers continue).");
                } else {
                    wiperController.setWaterSprayMode(WaterSprayMode::LIGHT_SPRAY);
                    logSystemEvent("Light spray activated (wipers continue).");
                }
                return true;

            case 'S':
                if (wiperController.getCurrentWaterSprayMode() == WaterSprayMode::HEAVY_SPRAY) {
                    wiperController.setWaterSprayMode(WaterSprayMode::OFF);
                    logSystemEvent("Heavy spray turned OFF (wipers continue).");
                } else {
                    wiperController.setWaterSprayMode(WaterSprayMode::HEAVY_SPRAY);
                    logSystemEvent("Heavy spray activated (wipers continue).");
                }
                return true;

            case 'x':
            case 'X':
                wiperController.setWaterSprayMode(WaterSprayMode::OFF);
                logSystemEvent("Water spray turned OFF (wipers continue).");
                return true;

            default:
                break;
        }
    }
    return false;
}

void WiperSystemManager::initializeSystem() {
    system("cls");
    OperatingMode initialOperatingMode = selectInitialOperatingMode();
    wiperController.setOperatingMode(initialOperatingMode);
    if (initialOperatingMode == OperatingMode::MANUAL) {
        selectManualWiperSpeed();
    }
    system("cls");
    printColoredText("Starting Rain-Sensing Wiper System...\n", COLOR_GREEN);
    std::cout << "Selected mode: ";
    std::string modeColor = (initialOperatingMode == OperatingMode::AUTOMATIC) ? COLOR_GREEN : COLOR_BLUE;
    std::string modeText = (initialOperatingMode == OperatingMode::AUTOMATIC) ? "AUTO" : "MANUAL";
    printColoredText(modeText + "\n", modeColor);
    printColoredText("Commands: 'm' (Manual), 'a' (Auto), 'q' (Quit)\n", COLOR_YELLOW);
    printColoredText("Spray controls: 's' (Light), 'S' (Heavy), 'x' (OFF spray)\n", COLOR_CYAN);
    if (initialOperatingMode == OperatingMode::MANUAL) {
        printColoredText("Manual controls: 0 (OFF), 1 (LOW), 2 (MEDIUM), 3 (HIGH)\n", COLOR_YELLOW);
    }
    std::cout << std::string(50, '-') << std::endl;
}

void WiperSystemManager::runSystem() {
    initializeSystem();

    auto lastAutoUpdate = std::chrono::steady_clock::now();
    std::chrono::milliseconds autoInterval(1000);

    auto lastManualUpdate = std::chrono::steady_clock::now();
    std::chrono::milliseconds manualInterval(1000);

    while (isSystemRunning) {
        processUserInput();

        if (!isSystemRunning) break;

        auto now = std::chrono::steady_clock::now();
        if (wiperController.getCurrentOperatingMode() == OperatingMode::AUTOMATIC) {
            if (now - lastAutoUpdate >= autoInterval) {
                auto sensorData = rainDetectionSensor.readSensorData();
                wiperController.processAutomaticModeOperation(sensorData);
                displaySystemStatus(sensorData);
                lastAutoUpdate = now;
            }
        } else {
            if (now - lastManualUpdate >= manualInterval) {
                RainSensor::SensorReadingData dummy{};
                dummy.isValidReading = true;
                dummy.lightPercentage = 100;
                dummy.isSuddenRainBurst = false;
                displaySystemStatus(dummy);
                lastManualUpdate = now;
            }
        }
        Sleep(50);
    }

    printColoredText("\nShutting down Rain-Sensing Wiper System...\n", COLOR_RED);
}
