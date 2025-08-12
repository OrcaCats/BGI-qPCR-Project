/*
 * Arduino Project Boilerplate
 * Configuration Header
 * 
 * This file contains all configuration constants and settings
 * for the Arduino project. Modify these values to customize
 * the behavior for your specific hardware and requirements.
 * 
 * Author: Your Name
 * Date: 2024
 * Version: 1.0.0
 */

#ifndef CONFIG_H
#define CONFIG_H

// =============================================================================
// BOARD CONFIGURATION
// =============================================================================

// Board type - uncomment the appropriate line
#define BOARD_ARDUINO_UNO
// #define BOARD_ARDUINO_NANO
// #define BOARD_ARDUINO_MEGA
// #define BOARD_ESP32
// #define BOARD_ESP8266

// =============================================================================
// PIN ASSIGNMENTS
// =============================================================================

// LED pins
#define STATUS_LED_PIN      13    // Built-in LED on most Arduino boards
#define ERROR_LED_PIN       12    // Error indicator LED
#define DEBUG_LED_PIN       11    // Debug LED

// Digital input pins
#define BUTTON_PIN          2     // Push button input
#define SWITCH_PIN          3     // Toggle switch input
#define SENSOR_DIGITAL_PIN  4     // Digital sensor input

// Digital output pins
#define RELAY_PIN           5     // Relay control
#define MOTOR_PIN           6     // Motor control
#define BUZZER_PIN          7     // Buzzer/speaker

// Analog input pins
#define TEMP_SENSOR_PIN     A0    // Temperature sensor
#define LIGHT_SENSOR_PIN    A1    // Light sensor
#define POTENTIOMETER_PIN   A2    // Potentiometer
#define PRESSURE_SENSOR_PIN A3    // Pressure sensor

// PWM pins (for analog output)
#define SERVO_PIN           9     // Servo motor
#define FAN_PIN             10    // Fan control

// Communication pins
#define I2C_SDA_PIN         20    // I2C data (Mega)
#define I2C_SCL_PIN         21    // I2C clock (Mega)
#define SPI_MOSI_PIN        11    // SPI MOSI
#define SPI_MISO_PIN        12    // SPI MISO
#define SPI_SCK_PIN         13    // SPI clock
#define SPI_SS_PIN          10    // SPI slave select

// =============================================================================
// TIMING CONFIGURATION
// =============================================================================

// Main loop timing
#define MAIN_LOOP_DELAY     10    // Delay in milliseconds between loop iterations

// LED timing
#define STATUS_LED_INTERVAL 1000  // Status LED blink interval (ms)
#define ERROR_LED_INTERVAL  500   // Error LED blink interval (ms)
#define DEBUG_LED_INTERVAL  200   // Debug LED blink interval (ms)

// Sensor reading intervals
#define TEMP_READ_INTERVAL  5000  // Temperature sensor read interval (ms)
#define LIGHT_READ_INTERVAL 2000  // Light sensor read interval (ms)
#define PRESSURE_READ_INTERVAL 1000 // Pressure sensor read interval (ms)

// Communication timing
#define SERIAL_TIMEOUT      1000  // Serial communication timeout (ms)
#define I2C_TIMEOUT         1000  // I2C communication timeout (ms)

// =============================================================================
// COMMUNICATION SETTINGS
// =============================================================================

// Serial communication
#define SERIAL_BAUD_RATE    9600  // Serial baud rate
#define SERIAL_BUFFER_SIZE  64    // Serial buffer size

// I2C settings
#define I2C_FREQUENCY       100000 // I2C frequency (100kHz)
#define I2C_TIMEOUT_MS      1000   // I2C timeout in milliseconds

// SPI settings
#define SPI_FREQUENCY       1000000 // SPI frequency (1MHz)

// =============================================================================
// SENSOR CONFIGURATION
// =============================================================================

// Temperature sensor settings
#define TEMP_SENSOR_TYPE    "DHT22" // Temperature sensor type
#define TEMP_UPDATE_INTERVAL 2000   // Temperature update interval (ms)
#define TEMP_OFFSET         0.0     // Temperature calibration offset

// Light sensor settings
#define LIGHT_SENSOR_TYPE   "LDR"   // Light sensor type
#define LIGHT_THRESHOLD     500     // Light threshold for triggering events

// Pressure sensor settings
#define PRESSURE_SENSOR_TYPE "BMP280" // Pressure sensor type
#define PRESSURE_OFFSET     0.0     // Pressure calibration offset

// =============================================================================
// THRESHOLD VALUES
// =============================================================================

// Temperature thresholds
#define TEMP_MIN_THRESHOLD  0.0     // Minimum temperature threshold (°C)
#define TEMP_MAX_THRESHOLD  50.0    // Maximum temperature threshold (°C)
#define TEMP_CRITICAL_HIGH  60.0    // Critical high temperature (°C)
#define TEMP_CRITICAL_LOW   -10.0   // Critical low temperature (°C)

// Pressure thresholds
#define PRESSURE_MIN_THRESHOLD 900.0  // Minimum pressure threshold (hPa)
#define PRESSURE_MAX_THRESHOLD 1100.0 // Maximum pressure threshold (hPa)

// Light thresholds
#define LIGHT_MIN_THRESHOLD 100     // Minimum light threshold
#define LIGHT_MAX_THRESHOLD 900     // Maximum light threshold

// =============================================================================
// DEBUG AND LOGGING
// =============================================================================

// Debug settings
#define DEBUG_ENABLED       true   // Enable debug output
#define DEBUG_LEVEL         2      // Debug level (0=none, 1=errors, 2=info, 3=verbose)

// Logging settings
#define LOG_ENABLED         true   // Enable logging
#define LOG_INTERVAL        10000  // Log interval (ms)
#define LOG_TO_SERIAL       true   // Log to serial
#define LOG_TO_SD           false  // Log to SD card (if available)

// =============================================================================
// SAFETY AND ERROR HANDLING
// =============================================================================

// Safety settings
#define EMERGENCY_STOP_ENABLED true // Enable emergency stop functionality
#define WATCHDOG_ENABLED     true   // Enable watchdog timer
#define WATCHDOG_TIMEOUT     8000   // Watchdog timeout (ms)

// Error handling
#define MAX_ERROR_COUNT     5      // Maximum consecutive errors before emergency stop
#define ERROR_RESET_TIME    30000  // Time to reset error count (ms)

// =============================================================================
// POWER MANAGEMENT
// =============================================================================

// Power settings
#define POWER_SAVE_MODE     false  // Enable power saving mode
#define SLEEP_INTERVAL      30000  // Sleep interval in power save mode (ms)
#define WAKE_ON_INTERRUPT   true   // Wake on interrupt in sleep mode

// Battery monitoring (if applicable)
#define BATTERY_MONITOR_ENABLED false // Enable battery monitoring
#define BATTERY_LOW_THRESHOLD 3.3    // Low battery threshold (V)
#define BATTERY_CRITICAL_THRESHOLD 3.0 // Critical battery threshold (V)

// =============================================================================
// WIRELESS COMMUNICATION (ESP32/ESP8266)
// =============================================================================

#ifdef BOARD_ESP32
// WiFi settings
#define WIFI_ENABLED        false  // Enable WiFi
#define WIFI_SSID           "YourWiFiSSID"
#define WIFI_PASSWORD       "YourWiFiPassword"
#define WIFI_TIMEOUT        10000  // WiFi connection timeout (ms)

// MQTT settings
#define MQTT_ENABLED        false  // Enable MQTT
#define MQTT_BROKER         "mqtt.example.com"
#define MQTT_PORT           1883
#define MQTT_CLIENT_ID      "ArduinoProject"
#define MQTT_USERNAME       "username"
#define MQTT_PASSWORD       "password"
#endif

// =============================================================================
// CALIBRATION AND OFFSETS
// =============================================================================

// Sensor calibration offsets
#define TEMP_CALIBRATION_OFFSET 0.0    // Temperature calibration offset
#define PRESSURE_CALIBRATION_OFFSET 0.0 // Pressure calibration offset
#define LIGHT_CALIBRATION_OFFSET 0     // Light sensor calibration offset

// =============================================================================
// FEATURE FLAGS
// =============================================================================

// Enable/disable features
#define FEATURE_LED_CONTROL     true   // LED control functionality
#define FEATURE_SERIAL_COMMANDS true   // Serial command processing
#define FEATURE_SENSOR_READING  true   // Sensor reading functionality
#define FEATURE_DATA_LOGGING    true   // Data logging functionality
#define FEATURE_WIRELESS        false  // Wireless communication
#define FEATURE_DISPLAY         false  // Display functionality
#define FEATURE_SD_CARD         false  // SD card functionality

// =============================================================================
// COMPILATION CHECKS
// =============================================================================

// Verify pin assignments don't conflict
#if STATUS_LED_PIN == ERROR_LED_PIN
#error "STATUS_LED_PIN and ERROR_LED_PIN cannot be the same"
#endif

#if STATUS_LED_PIN == DEBUG_LED_PIN
#error "STATUS_LED_PIN and DEBUG_LED_PIN cannot be the same"
#endif

#if ERROR_LED_PIN == DEBUG_LED_PIN
#error "ERROR_LED_PIN and DEBUG_LED_PIN cannot be the same"
#endif

// =============================================================================
// MACROS AND UTILITIES
// =============================================================================

// Debug macros
#ifdef DEBUG_ENABLED
  #define DEBUG_PRINT(x) Serial.print(x)
  #define DEBUG_PRINTLN(x) Serial.println(x)
  #define DEBUG_PRINTF(fmt, ...) Serial.printf(fmt, __VA_ARGS__)
#else
  #define DEBUG_PRINT(x)
  #define DEBUG_PRINTLN(x)
  #define DEBUG_PRINTF(fmt, ...)
#endif

// Error handling macros
#define SET_ERROR_LED() digitalWrite(ERROR_LED_PIN, HIGH)
#define CLEAR_ERROR_LED() digitalWrite(ERROR_LED_PIN, LOW)
#define TOGGLE_ERROR_LED() digitalWrite(ERROR_LED_PIN, !digitalRead(ERROR_LED_PIN))

// Utility macros
#define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0]))
#define MIN(a,b) ((a) < (b) ? (a) : (b))
#define MAX(a,b) ((a) > (b) ? (a) : (b))
#define CONSTRAIN(x, a, b) ((x) < (a) ? (a) : ((x) > (b) ? (b) : (x)))

#endif // CONFIG_H
