
# Rain-Sensing Wiper System

A comprehensive C++ simulation of an intelligent rain-sensing windshield wiper system with real-time sensor monitoring, automatic speed adjustment, advanced 10-second turn-off delay functionality, and complete Doxygen documentation.

## 📚 Documentation

This project includes **comprehensive Doxygen documentation** covering all classes, methods, and key algorithms. The documentation provides:

- **Complete API reference** for all classes and functions
- **Detailed parameter and return value descriptions**
- **Algorithm explanations** for complex logic sections
- **Usage examples** and best practices
- **Cross-platform compatibility notes**
- **Professional-grade technical documentation**

### Generating Documentation

To generate HTML documentation using Doxygen:

```bash
# Install Doxygen (if not already installed)
# Windows: Download from http://www.doxygen.nl/download.html
# Linux: sudo apt-get install doxygen
# macOS: brew install doxygen

# Generate documentation
doxygen -g          # Create default Doxyfile configuration
doxygen Doxyfile    # Generate HTML documentation

# Open documentation
# The generated docs will be in html/index.html
```

The documentation includes:
- **Main project overview** with architecture details
- **Class hierarchy** and relationships
- **Method documentation** with preconditions and postconditions
- **Algorithm explanations** for rain detection logic
- **Code examples** and usage patterns

## Features

### Core Functionality
- **Dual Operating Modes**: Manual and Automatic operation
- **Advanced Rain Sensing**: Intelligent sensor with updated mapping logic
- **10-Second Turn-Off Delay**: Prevents premature wiper shutdown in AUTO mode
- **Countdown Cancellation**: Immediate response when rain returns during countdown
- **Sudden Rain Burst Detection**: Triggers HIGH speed when sensor drops below 20%
- **Sensor Failure Detection**: Graceful handling with safety mode activation
- **Water Spray System**: Light and heavy spray with automatic wiper activation

### Rain Detection Logic
- **90-100% light** → OFF (with 10-second delay when transitioning from active wipers)
- **50-89% light** → LOW speed
- **20-49% light** → MEDIUM speed  
- **0-19% light** → HIGH speed

### Automatic Mode Features
- **Smart Speed Mapping**: Responds to different rain intensities
- **Intelligent Turn-Off Logic**: Wipers switch to LOW at 90%+, then countdown to OFF
- **Sudden Rain Detection**: HIGH speed when burst results in <20% reading
- **Safety Mode**: LOW speed activation on sensor failure

### Manual Mode Features
- **Complete Wiper Control**: Independent speed settings (OFF, LOW, MEDIUM, HIGH)
- **Water Spray System**: Light spray and heavy spray controls
- **Spray with Wiper**: Automatic wiper activation when spray is used

## System Requirements

- **Operating System**: Windows (primary), cross-platform compatible
- **Compiler**: GCC/MinGW with C++11 support or later
- **Dependencies**: Standard C++ libraries, Windows Console API

## Installation & Compilation

### Quick Start
```bash
# Build the system
.\build.bat

# Run the program
.\WiperSystemPureAuto.exe

# Run automated tests
g++ -Wall -Wextra -Wpedantic -std=c++11 AutomatedTests.cpp ColorUtilities.cpp WiperEnums.cpp RainSensor.cpp WindshieldWiperController.cpp WiperSystemManager.cpp -o AutomatedTests.exe
.\AutomatedTests.exe
```

### Manual Compilation
```bash
# Standard compilation
g++ -Wall -Wextra -Wpedantic -std=c++11 main.cpp ColorUtilities.cpp WiperEnums.cpp RainSensor.cpp WindshieldWiperController.cpp WiperSystemManager.cpp -o WiperSystemPureAuto.exe

# Compile tests
g++ -Wall -Wextra -Wpedantic -std=c++11 AutomatedTests.cpp ColorUtilities.cpp WiperEnums.cpp RainSensor.cpp WindshieldWiperController.cpp WiperSystemManager.cpp -o AutomatedTests.exe
```

## Technical Architecture

### Class Structure

#### `RainSensor` Class
- **Purpose**: Simulates rain sensor with realistic behavior
- **Features**: 
  - Random light percentage generation (0-100%)
  - Sensor failure simulation
  - Sudden rain burst detection (>30% drop in light percentage)

#### `WindshieldWiperController` Class
- **Purpose**: Core system logic with advanced timing
- **Key Methods**:
  - `mapLightPercentageToWiperSpeed()` - Rain intensity to speed mapping
  - `processAutomaticModeOperation()` - Handles automatic mode logic
  - `activateWaterSprayWithWiper()` - Spray system control
  - Turn-off delay mechanism with countdown timer

#### `WiperSystemManager` Class
- **Purpose**: System orchestration and user interface
- **Features**:
  - Mode switching between manual and automatic
  - Real-time status display
  - User input handling

### Key Algorithms

#### Rain Intensity Mapping
```cpp
if (lightPercentage >= 90.0) return WindshieldWiperSpeed::OFF;
else if (lightPercentage >= 50.0) return WindshieldWiperSpeed::LOW;
else if (lightPercentage >= 20.0) return WindshieldWiperSpeed::MEDIUM;
else return WindshieldWiperSpeed::HIGH;
```

#### 10-Second Turn-Off Delay Logic
- When sensor reaches 90%+ and wipers are active:
  1. Switch to LOW speed immediately
  2. Start 10-second countdown
  3. Turn OFF after countdown completes
  4. Cancel countdown if rain returns (sensor drops below 80%)

#### Sudden Rain Detection
- Triggers HIGH speed only when sudden burst results in <20% light reading
- Cancels any active countdown timer

## Testing

### Unit Test Suite
The system includes a comprehensive unit test suite that covers:

1. **System Initialization** - Startup state verification
2. **Light Percentage Mapping** - Rain detection logic testing
3. **Manual Mode Operations** - User control testing
4. **Water Spray with Wiper** - Spray functionality testing
5. **Automatic Mode Basic Operation** - Auto response testing
6. **Turn-Off Delay Mechanism** - Countdown logic testing
7. **Sudden Rain Burst Response** - Emergency handling testing
8. **Sensor Failure Handling** - Safety feature testing
9. **Boundary Conditions** - Edge case testing
10. **Enum Conversions** - Utility function testing

### Running Tests
```bash
# Compile and run tests
g++ -Wall -Wextra -Wpedantic -std=c++11 AutomatedTests.cpp ColorUtilities.cpp WiperEnums.cpp RainSensor.cpp WindshieldWiperController.cpp WiperSystemManager.cpp -o AutomatedTests.exe
.\AutomatedTests.exe
```

Expected output: "ALL UNIT TESTS PASSED SUCCESSFULLY"

## Usage Examples

### Automatic Mode Operation
```
Rain-Sensing Wiper System - Unit Test Suite


Testing: System Initialization

PASS: System initializes correctly

Testing: Light Percentage Mapping

PASS: Light percentage mapping works correctly

[... additional test results ...]


ALL UNIT TESTS PASSED SUCCESSFULLY
Rain-Sensing Wiper System is functioning correctly

```

## Code Quality Features

- **Modern C++11**: Uses modern C++ features and best practices
- **Warning-Free Compilation**: Compiles cleanly with strict warning flags
- **Comprehensive Testing**: Unit tests with assert-based validation
- **Memory Safety**: No dynamic allocation, stack-based design
- **Exception Safety**: Robust error handling throughout
- **Clean Architecture**: Clear separation of concerns

## Performance Features

- **Efficient Timing**: Precise countdown calculations using chrono library
- **Responsive Controls**: Quick response to user input and sensor changes
- **Minimal CPU Usage**: Optimized update intervals
- **Accurate Timing**: Millisecond-precision countdown timer

## Project Structure

```
rain_sensing_wipers/
├── main.cpp                    # Main program entry point
├── WindshieldWiperController.* # Core wiper control logic
├── RainSensor.*               # Rain sensor simulation
├── WiperSystemManager.*       # System management and UI
├── WiperEnums.*              # Enumerations and utilities
├── ColorUtilities.*          # Console color management
├── AutomatedTests.cpp        # Unit test suite
├── build.bat                 # Build script
└── README.md                 # This file
```

## Recent Updates

### Current Version Features
- **Updated Rain Logic**: 90-100% OFF, 50-89% LOW, 20-49% MEDIUM, <20% HIGH
- **10-Second Delay**: Intelligent turn-off delay with countdown
- **Enhanced Safety**: Sensor failure handling with LOW speed fallback
- **Comprehensive Testing**: Unit test suite with assert-based validation
- **Clean Architecture**: Simplified, maintainable code structure

## License

This project is provided as-is for educational and demonstration purposes.

## Author

Rain-Sensing Wiper System - An advanced automotive simulation demonstrating intelligent sensor processing, real-time system control, and professional software architecture in C++.


**Last Updated**: 2024  
**Compatibility**: Windows with GCC/MinGW, Cross-platform compatible

# rain_sensing_wipers
 06dace1 (Initial commit)
