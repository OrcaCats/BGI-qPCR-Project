/*
 * Arduino Project Boilerplate
 * Debug Utilities Header
 * 
 * This file contains debug functions and macros for development
 * and troubleshooting of Arduino projects.
 * 
 * Author: Your Name
 * Date: 2024
 * Version: 1.0.0
 */

#ifndef DEBUG_H
#define DEBUG_H

#include "config.h"

// =============================================================================
// DEBUG LEVELS
// =============================================================================

#define DEBUG_LEVEL_NONE    0
#define DEBUG_LEVEL_ERROR   1
#define DEBUG_LEVEL_INFO    2
#define DEBUG_LEVEL_VERBOSE 3

// =============================================================================
// DEBUG MACROS
// =============================================================================

// Conditional debug printing based on debug level
#define DEBUG_ERROR(x)   if (DEBUG_LEVEL >= DEBUG_LEVEL_ERROR) { Serial.print(F("[ERROR] ")); Serial.println(x); }
#define DEBUG_INFO(x)    if (DEBUG_LEVEL >= DEBUG_LEVEL_INFO) { Serial.print(F("[INFO] ")); Serial.println(x); }
#define DEBUG_VERBOSE(x) if (DEBUG_LEVEL >= DEBUG_LEVEL_VERBOSE) { Serial.print(F("[VERBOSE] ")); Serial.println(x); }

// Debug with formatting
#define DEBUG_ERRORF(fmt, ...)   if (DEBUG_LEVEL >= DEBUG_LEVEL_ERROR) { Serial.print(F("[ERROR] ")); Serial.printf(fmt, __VA_ARGS__); }
#define DEBUG_INFOF(fmt, ...)    if (DEBUG_LEVEL >= DEBUG_LEVEL_INFO) { Serial.print(F("[INFO] ")); Serial.printf(fmt, __VA_ARGS__); }
#define DEBUG_VERBOSEF(fmt, ...) if (DEBUG_LEVEL >= DEBUG_LEVEL_VERBOSE) { Serial.print(F("[VERBOSE] ")); Serial.printf(fmt, __VA_ARGS__); }

// =============================================================================
// FUNCTION PROTOTYPES
// =============================================================================

void debugInit();
void debugPrintSystemInfo();
void debugPrintPinStates();
void debugPrintMemoryUsage();
void debugPrintUptime();
void debugPrintSensorValues();
void debugPrintErrorCount();
void debugPrintConfig();

// =============================================================================
// DEBUG FUNCTIONS
// =============================================================================

/*
 * Initialize debug system
 */
void debugInit() {
  if (DEBUG_ENABLED) {
    Serial.println(F("=== Debug System Initialized ==="));
    Serial.print(F("Debug Level: "));
    Serial.println(DEBUG_LEVEL);
    Serial.print(F("Serial Baud Rate: "));
    Serial.println(SERIAL_BAUD_RATE);
    Serial.println();
  }
}

/*
 * Print system information
 */
void debugPrintSystemInfo() {
  if (!DEBUG_ENABLED || DEBUG_LEVEL < DEBUG_LEVEL_INFO) return;
  
  Serial.println(F("=== System Information ==="));
  Serial.print(F("Board: "));
  
  #ifdef BOARD_ARDUINO_UNO
    Serial.println(F("Arduino UNO"));
  #elif defined(BOARD_ARDUINO_NANO)
    Serial.println(F("Arduino Nano"));
  #elif defined(BOARD_ARDUINO_MEGA)
    Serial.println(F("Arduino Mega"));
  #elif defined(BOARD_ESP32)
    Serial.println(F("ESP32"));
  #elif defined(BOARD_ESP8266)
    Serial.println(F("ESP8266"));
  #else
    Serial.println(F("Unknown"));
  #endif
  
  Serial.print(F("Free Memory: "));
  Serial.print(freeMemory());
  Serial.println(F(" bytes"));
  
  Serial.print(F("Uptime: "));
  Serial.print(millis() / 1000);
  Serial.println(F(" seconds"));
  Serial.println();
}

/*
 * Print current pin states
 */
void debugPrintPinStates() {
  if (!DEBUG_ENABLED || DEBUG_LEVEL < DEBUG_LEVEL_VERBOSE) return;
  
  Serial.println(F("=== Pin States ==="));
  Serial.print(F("Status LED (Pin "));
  Serial.print(STATUS_LED_PIN);
  Serial.print(F("): "));
  Serial.println(digitalRead(STATUS_LED_PIN) ? F("HIGH") : F("LOW"));
  
  Serial.print(F("Error LED (Pin "));
  Serial.print(ERROR_LED_PIN);
  Serial.print(F("): "));
  Serial.println(digitalRead(ERROR_LED_PIN) ? F("HIGH") : F("LOW"));
  
  Serial.print(F("Button (Pin "));
  Serial.print(BUTTON_PIN);
  Serial.print(F("): "));
  Serial.println(digitalRead(BUTTON_PIN) ? F("HIGH") : F("LOW"));
  
  Serial.print(F("Switch (Pin "));
  Serial.print(SWITCH_PIN);
  Serial.print(F("): "));
  Serial.println(digitalRead(SWITCH_PIN) ? F("HIGH") : F("LOW"));
  Serial.println();
}

/*
 * Print memory usage information
 */
void debugPrintMemoryUsage() {
  if (!DEBUG_ENABLED || DEBUG_LEVEL < DEBUG_LEVEL_INFO) return;
  
  int freeMem = freeMemory();
  Serial.print(F("Free Memory: "));
  Serial.print(freeMem);
  Serial.println(F(" bytes"));
  
  // Calculate memory usage percentage (approximate)
  #ifdef BOARD_ARDUINO_UNO
    int totalMem = 2048; // 2KB for Arduino UNO
  #elif defined(BOARD_ARDUINO_MEGA)
    int totalMem = 8192; // 8KB for Arduino Mega
  #else
    int totalMem = 2048; // Default assumption
  #endif
  
  int usedMem = totalMem - freeMem;
  int usagePercent = (usedMem * 100) / totalMem;
  
  Serial.print(F("Memory Usage: "));
  Serial.print(usagePercent);
  Serial.println(F("%"));
  
  if (usagePercent > 80) {
    DEBUG_ERROR(F("WARNING: High memory usage detected!"));
  }
}

/*
 * Print system uptime
 */
void debugPrintUptime() {
  if (!DEBUG_ENABLED || DEBUG_LEVEL < DEBUG_LEVEL_INFO) return;
  
  unsigned long uptime = millis();
  unsigned long seconds = uptime / 1000;
  unsigned long minutes = seconds / 60;
  unsigned long hours = minutes / 60;
  unsigned long days = hours / 24;
  
  Serial.print(F("Uptime: "));
  if (days > 0) {
    Serial.print(days);
    Serial.print(F("d "));
  }
  if (hours > 0 || days > 0) {
    Serial.print(hours % 24);
    Serial.print(F("h "));
  }
  if (minutes > 0 || hours > 0 || days > 0) {
    Serial.print(minutes % 60);
    Serial.print(F("m "));
  }
  Serial.print(seconds % 60);
  Serial.println(F("s"));
}

/*
 * Print sensor values (if available)
 */
void debugPrintSensorValues() {
  if (!DEBUG_ENABLED || DEBUG_LEVEL < DEBUG_LEVEL_INFO) return;
  
  Serial.println(F("=== Sensor Values ==="));
  
  // Temperature sensor
  int tempRaw = analogRead(TEMP_SENSOR_PIN);
  Serial.print(F("Temperature (Raw): "));
  Serial.println(tempRaw);
  
  // Light sensor
  int lightRaw = analogRead(LIGHT_SENSOR_PIN);
  Serial.print(F("Light (Raw): "));
  Serial.println(lightRaw);
  
  // Pressure sensor
  int pressureRaw = analogRead(PRESSURE_SENSOR_PIN);
  Serial.print(F("Pressure (Raw): "));
  Serial.println(pressureRaw);
  
  Serial.println();
}

/*
 * Print error count and status
 */
void debugPrintErrorCount() {
  if (!DEBUG_ENABLED || DEBUG_LEVEL < DEBUG_LEVEL_ERROR) return;
  
  // This would be implemented with actual error tracking
  Serial.println(F("=== Error Status ==="));
  Serial.println(F("Error tracking not implemented yet"));
  Serial.println();
}

/*
 * Print current configuration
 */
void debugPrintConfig() {
  if (!DEBUG_ENABLED || DEBUG_LEVEL < DEBUG_LEVEL_INFO) return;
  
  Serial.println(F("=== Configuration ==="));
  Serial.print(F("Main Loop Delay: "));
  Serial.print(MAIN_LOOP_DELAY);
  Serial.println(F(" ms"));
  
  Serial.print(F("Status LED Interval: "));
  Serial.print(STATUS_LED_INTERVAL);
  Serial.println(F(" ms"));
  
  Serial.print(F("Serial Baud Rate: "));
  Serial.println(SERIAL_BAUD_RATE);
  
  Serial.print(F("Debug Enabled: "));
  Serial.println(DEBUG_ENABLED ? F("Yes") : F("No"));
  
  Serial.print(F("Logging Enabled: "));
  Serial.println(LOG_ENABLED ? F("Yes") : F("No"));
  
  Serial.println();
}

// =============================================================================
// UTILITY FUNCTIONS
// =============================================================================

/*
 * Get free memory (works on most Arduino boards)
 */
int freeMemory() {
  extern int __heap_start, *__brkval;
  int v;
  return (int) &v - (__brkval == 0 ? (int) &__heap_start : (int) __brkval);
}

/*
 * Print a formatted timestamp
 */
void debugPrintTimestamp() {
  if (!DEBUG_ENABLED) return;
  
  unsigned long uptime = millis();
  unsigned long seconds = uptime / 1000;
  unsigned long minutes = seconds / 60;
  unsigned long hours = minutes / 60;
  
  Serial.print(F("["));
  if (hours < 10) Serial.print(F("0"));
  Serial.print(hours);
  Serial.print(F(":"));
  if (minutes % 60 < 10) Serial.print(F("0"));
  Serial.print(minutes % 60);
  Serial.print(F(":"));
  if (seconds % 60 < 10) Serial.print(F("0"));
  Serial.print(seconds % 60);
  Serial.print(F("] "));
}

/*
 * Print a separator line for debug output
 */
void debugPrintSeparator() {
  if (!DEBUG_ENABLED) return;
  Serial.println(F("----------------------------------------"));
}

/*
 * Print debug banner
 */
void debugPrintBanner(const char* title) {
  if (!DEBUG_ENABLED) return;
  Serial.println();
  Serial.print(F("=== "));
  Serial.print(title);
  Serial.println(F(" ==="));
}

#endif // DEBUG_H
