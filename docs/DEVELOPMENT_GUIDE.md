# Arduino Project Boilerplate - Development Guide

This guide provides comprehensive instructions for developing Arduino projects using the boilerplate template.

## Table of Contents

1. [Project Structure](#project-structure)
2. [Getting Started](#getting-started)
3. [Configuration](#configuration)
4. [Development Workflow](#development-workflow)
5. [Adding New Features](#adding-new-features)
6. [Testing](#testing)
7. [Debugging](#debugging)
8. [Best Practices](#best-practices)
9. [Troubleshooting](#troubleshooting)
10. [Deployment](#deployment)

## Project Structure

```
BGI-qPCR-Project/
├── src/                    # Source code directory
│   ├── main.ino           # Main Arduino sketch
│   ├── config.h           # Configuration constants
│   └── utils/             # Utility functions
│       ├── debug.h        # Debug utilities
│       ├── led_control.h  # LED control functions
│       ├── serial_handler.h # Serial communication
│       ├── globals.h      # Global variables
│       └── globals.cpp    # Global variables implementation
├── lib/                   # Custom libraries
│   └── requirements.txt   # Library dependencies
├── docs/                  # Documentation
│   └── DEVELOPMENT_GUIDE.md # This file
├── examples/              # Example sketches
│   └── basic_led_control.ino
├── tests/                 # Test files
├── .vscode/              # VS Code configuration
├── .gitignore            # Git ignore rules
├── platformio.ini        # PlatformIO configuration
└── README.md             # Project overview
```

## Getting Started

### Prerequisites

- Arduino IDE 2.0 or later
- Arduino board (UNO, Nano, Mega, ESP32, ESP8266)
- USB cable for programming
- Required libraries (see `lib/requirements.txt`)

### Installation

1. **Clone the repository:**
   ```bash
   git clone <your-repo-url>
   cd BGI-qPCR-Project
   ```

2. **Open in Arduino IDE:**
   - Launch Arduino IDE
   - Go to `File > Open`
   - Navigate to `src/main.ino`
   - Click "Open"

3. **Install required libraries:**
   - Go to `Tools > Manage Libraries`
   - Search and install libraries from `lib/requirements.txt`
   - Common libraries to install:
     - DHT sensor library
     - Adafruit BMP280 Library
     - FastLED
     - ArduinoJson

4. **Configure your board:**
   - Go to `Tools > Board`
   - Select your Arduino board
   - Go to `Tools > Port`
   - Select the correct COM port

5. **Upload the sketch:**
   - Click the "Upload" button (→)
   - Wait for compilation and upload to complete

## Configuration

### Main Configuration File (`src/config.h`)

The main configuration file contains all project settings:

```cpp
// Board configuration
#define BOARD_ARDUINO_UNO

// Pin assignments
#define STATUS_LED_PIN      13
#define ERROR_LED_PIN       12
#define DEBUG_LED_PIN       11

// Timing settings
#define MAIN_LOOP_DELAY     10
#define STATUS_LED_INTERVAL 1000

// Communication settings
#define SERIAL_BAUD_RATE    9600

// Debug settings
#define DEBUG_ENABLED       true
#define DEBUG_LEVEL         2
```

### Key Configuration Sections

#### Pin Assignments
```cpp
// LED pins
#define STATUS_LED_PIN      13    // Built-in LED
#define ERROR_LED_PIN       12    // Error indicator
#define DEBUG_LED_PIN       11    // Debug LED

// Digital inputs
#define BUTTON_PIN          2     // Push button
#define SWITCH_PIN          3     // Toggle switch

// Analog inputs
#define TEMP_SENSOR_PIN     A0    // Temperature sensor
#define LIGHT_SENSOR_PIN    A1    // Light sensor
```

#### Timing Configuration
```cpp
// Main loop timing
#define MAIN_LOOP_DELAY     10    // ms between loop iterations

// LED timing
#define STATUS_LED_INTERVAL 1000  // Status LED blink interval
#define ERROR_LED_INTERVAL  500   // Error LED blink interval
```

#### Debug Settings
```cpp
// Debug levels: 0=none, 1=errors, 2=info, 3=verbose
#define DEBUG_ENABLED       true
#define DEBUG_LEVEL         2
```

## Development Workflow

### 1. Project Setup

1. **Copy the boilerplate:**
   ```bash
   cp -r BGI-qPCR-Project my-new-project
   cd my-new-project
   ```

2. **Customize configuration:**
   - Edit `src/config.h` for your hardware
   - Update pin assignments
   - Set timing parameters

3. **Initialize git repository:**
   ```bash
   git init
   git add .
   git commit -m "Initial commit"
   ```

### 2. Development Process

1. **Create feature branch:**
   ```bash
   git checkout -b feature/new-feature
   ```

2. **Make changes:**
   - Edit source files
   - Test on hardware
   - Update documentation

3. **Test thoroughly:**
   - Run unit tests
   - Test on target hardware
   - Verify functionality

4. **Commit changes:**
   ```bash
   git add .
   git commit -m "Add new feature"
   ```

5. **Merge to main:**
   ```bash
   git checkout main
   git merge feature/new-feature
   ```

### 3. Using PlatformIO (Optional)

If using PlatformIO instead of Arduino IDE:

1. **Install PlatformIO:**
   ```bash
   pip install platformio
   ```

2. **Build project:**
   ```bash
   pio run
   ```

3. **Upload to board:**
   ```bash
   pio run --target upload
   ```

4. **Monitor serial output:**
   ```bash
   pio device monitor
   ```

## Adding New Features

### 1. Adding New Sensors

1. **Update configuration:**
   ```cpp
   // In config.h
   #define NEW_SENSOR_PIN    A4
   #define NEW_SENSOR_INTERVAL 5000
   ```

2. **Create sensor utility:**
   ```cpp
   // In src/utils/sensor_handler.h
   void initNewSensor();
   float readNewSensor();
   ```

3. **Update main sketch:**
   ```cpp
   // In main.ino
   void setup() {
     initNewSensor();
   }
   
   void loop() {
     if (millis() - lastNewSensorRead >= NEW_SENSOR_INTERVAL) {
       float value = readNewSensor();
       // Process value
       lastNewSensorRead = millis();
     }
   }
   ```

### 2. Adding New Communication Protocols

1. **Add library dependencies:**
   ```cpp
   // In lib/requirements.txt
   NewProtocol@^1.0.0
   ```

2. **Create communication handler:**
   ```cpp
   // In src/utils/communication.h
   void initNewProtocol();
   void sendDataNewProtocol(String data);
   ```

3. **Integrate into main loop:**
   ```cpp
   // In main.ino
   void setup() {
     initNewProtocol();
   }
   
   void loop() {
     // Handle new protocol communication
     handleNewProtocol();
   }
   ```

### 3. Adding New LED Patterns

1. **Define new pattern:**
   ```cpp
   // In led_control.h
   #define LED_PATTERN_CUSTOM 6
   ```

2. **Implement pattern logic:**
   ```cpp
   // In led_control.h
   case LED_PATTERN_CUSTOM:
     // Custom pattern implementation
     break;
   ```

3. **Use new pattern:**
   ```cpp
   setLEDPattern(LED_PATTERN_CUSTOM);
   ```

## Testing

### 1. Unit Testing

Create test files in the `tests/` directory:

```cpp
// tests/test_led_control.cpp
#include <unity.h>
#include "../src/utils/led_control.h"

void test_led_init() {
    ledInit();
    TEST_ASSERT_EQUAL(LOW, digitalRead(STATUS_LED_PIN));
    TEST_ASSERT_EQUAL(LOW, digitalRead(ERROR_LED_PIN));
}

void test_led_blink() {
    blinkLED(STATUS_LED_PIN, 1, 100);
    TEST_ASSERT_EQUAL(LOW, digitalRead(STATUS_LED_PIN));
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_led_init);
    RUN_TEST(test_led_blink);
    return UNITY_END();
}
```

### 2. Hardware Testing

1. **LED Test:**
   ```cpp
   // Run LED test sequence
   ledTestSequence();
   ```

2. **Sensor Test:**
   ```cpp
   // Test all sensors
   printSensorData();
   ```

3. **Communication Test:**
   ```cpp
   // Test serial communication
   Serial.println("Communication test");
   ```

### 3. Integration Testing

1. **Full system test:**
   ```cpp
   // Test complete system functionality
   void runSystemTest() {
     // Initialize all systems
     // Run through all features
     // Verify expected behavior
   }
   ```

## Debugging

### 1. Using Debug Macros

```cpp
// Debug output based on level
DEBUG_ERROR("Critical error occurred");
DEBUG_INFO("System status: OK");
DEBUG_VERBOSE("Detailed debug info");

// Debug with formatting
DEBUG_ERRORF("Error code: %d", errorCode);
DEBUG_INFOF("Temperature: %.2f°C", temperature);
```

### 2. Serial Debugging

```cpp
// Print system information
debugPrintSystemInfo();

// Print pin states
debugPrintPinStates();

// Print memory usage
debugPrintMemoryUsage();

// Print sensor values
debugPrintSensorValues();
```

### 3. LED Debugging

```cpp
// Set debug LED pattern
setLEDPattern(LED_PATTERN_DEBUG);

// Toggle debug LED
toggleDebugLED();

// Show system status through LEDs
showSystemStatus(SYSTEM_STATE_ERROR);
```

### 4. Common Debug Commands

```cpp
// Serial commands for debugging
help          // Show available commands
status        // Show system status
debug 3       // Set debug level to verbose
led debug on  // Turn on debug LED
sensor all    // Read all sensors
test led      // Run LED test
```

## Best Practices

### 1. Code Organization

- **Keep functions small and focused**
- **Use meaningful variable names**
- **Add comments for complex logic**
- **Group related functions together**

### 2. Memory Management

- **Use `F()` macro for strings in Serial.print**
- **Avoid dynamic memory allocation**
- **Monitor memory usage with `freeMemory()`**
- **Use PROGMEM for large data arrays**

### 3. Error Handling

- **Check sensor readings for validity**
- **Implement timeout mechanisms**
- **Use error codes and descriptions**
- **Provide graceful degradation**

### 4. Performance Optimization

- **Minimize delays in main loop**
- **Use non-blocking timing**
- **Optimize sensor reading intervals**
- **Use efficient data structures**

### 5. Documentation

- **Document all public functions**
- **Include hardware requirements**
- **Provide wiring diagrams**
- **Maintain changelog**

## Troubleshooting

### Common Issues

#### 1. Compilation Errors

**Problem:** Missing library dependencies
**Solution:** Install required libraries via Arduino Library Manager

**Problem:** Pin conflicts
**Solution:** Check pin assignments in `config.h` for conflicts

#### 2. Upload Issues

**Problem:** Board not found
**Solution:** Check USB connection and port selection

**Problem:** Upload timeout
**Solution:** Press reset button on board during upload

#### 3. Runtime Issues

**Problem:** System freezes
**Solution:** Check for infinite loops or blocking delays

**Problem:** Incorrect sensor readings
**Solution:** Verify wiring and sensor configuration

#### 4. Memory Issues

**Problem:** Low memory warnings
**Solution:** Optimize string usage and reduce debug output

**Problem:** Stack overflow
**Solution:** Reduce function call depth and local variables

### Debugging Checklist

- [ ] Check serial output for error messages
- [ ] Verify pin connections
- [ ] Test individual components
- [ ] Check power supply
- [ ] Verify library versions
- [ ] Test with minimal code
- [ ] Check for timing issues

## Deployment

### 1. Production Build

1. **Optimize for production:**
   ```cpp
   // In config.h
   #define DEBUG_ENABLED false
   #define DEBUG_LEVEL 0
   #define LOG_INTERVAL 10000
   ```

2. **Remove debug code:**
   - Comment out debug prints
   - Remove test functions
   - Optimize memory usage

3. **Test thoroughly:**
   - Run full system tests
   - Test under various conditions
   - Verify reliability

### 2. Version Management

1. **Update version number:**
   ```cpp
   // In main.ino
   #define FIRMWARE_VERSION "1.0.0"
   ```

2. **Create release tag:**
   ```bash
   git tag -a v1.0.0 -m "Release version 1.0.0"
   git push origin v1.0.0
   ```

3. **Document changes:**
   - Update README.md
   - Create changelog
   - Update documentation

### 3. Distribution

1. **Create release package:**
   - Include source code
   - Include documentation
   - Include wiring diagrams
   - Include example sketches

2. **Provide installation instructions:**
   - Hardware requirements
   - Software requirements
   - Step-by-step setup
   - Troubleshooting guide

## Conclusion

This development guide provides a comprehensive framework for building Arduino projects using the boilerplate template. Follow these guidelines to create robust, maintainable, and well-documented Arduino applications.

For additional support or questions, please refer to the project documentation or create an issue in the repository.
