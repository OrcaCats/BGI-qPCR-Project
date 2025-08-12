/*
 * Arduino Project Boilerplate
 * Global Variables Header
 * 
 * This file contains global variables and state management
 * for the Arduino project.
 * 
 * Author: Your Name
 * Date: 2024
 * Version: 1.0.0
 */

#ifndef GLOBALS_H
#define GLOBALS_H

#include "config.h"

// =============================================================================
// GLOBAL VARIABLES
// =============================================================================

// LED control variables
extern unsigned long lastLEDUpdate;
extern int currentLEDPattern;
extern bool statusLEDState;
extern bool errorLEDState;
extern bool debugLEDState;

// Timing variables
extern unsigned long lastBlinkTime;
extern unsigned long lastSerialTime;
extern unsigned long lastSensorRead;
extern unsigned long lastLogTime;
extern unsigned long lastDebugTime;

// System state variables
extern int systemState;
extern int errorCount;
extern unsigned long lastErrorTime;
extern bool systemInitialized;
extern bool emergencyStopActive;

// Sensor data variables
extern float temperature;
extern float humidity;
extern float pressure;
extern int lightLevel;
extern bool buttonPressed;
extern bool switchState;

// Communication variables
extern String serialBuffer;
extern bool serialCommandReady;
extern unsigned long lastSerialCommand;

// Debug and logging variables
extern int debugLevel;
extern bool loggingEnabled;
extern unsigned long logCounter;

// =============================================================================
// SYSTEM STATES
// =============================================================================

#define SYSTEM_STATE_INIT        0
#define SYSTEM_STATE_RUNNING     1
#define SYSTEM_STATE_ERROR       2
#define SYSTEM_STATE_WARNING     3
#define SYSTEM_STATE_MAINTENANCE 4
#define SYSTEM_STATE_EMERGENCY   5

// =============================================================================
// ERROR CODES
// =============================================================================

#define ERROR_NONE               0
#define ERROR_SENSOR_FAILURE     1
#define ERROR_COMMUNICATION      2
#define ERROR_MEMORY_LOW         3
#define ERROR_TEMPERATURE_HIGH   4
#define ERROR_TEMPERATURE_LOW    5
#define ERROR_PRESSURE_HIGH      6
#define ERROR_PRESSURE_LOW       7
#define ERROR_LIGHT_HIGH         8
#define ERROR_LIGHT_LOW          9
#define ERROR_SYSTEM_FAULT       10

// =============================================================================
// FUNCTION PROTOTYPES
// =============================================================================

void initializeGlobals();
void resetGlobals();
void updateSystemState(int newState);
void incrementErrorCount();
void resetErrorCount();
bool isSystemHealthy();
void setEmergencyStop(bool active);

// =============================================================================
// GLOBAL INITIALIZATION
// =============================================================================

/*
 * Initialize all global variables
 */
void initializeGlobals() {
  // LED variables
  lastLEDUpdate = 0;
  currentLEDPattern = 0;
  statusLEDState = false;
  errorLEDState = false;
  debugLEDState = false;
  
  // Timing variables
  lastBlinkTime = 0;
  lastSerialTime = 0;
  lastSensorRead = 0;
  lastLogTime = 0;
  lastDebugTime = 0;
  
  // System state variables
  systemState = SYSTEM_STATE_INIT;
  errorCount = 0;
  lastErrorTime = 0;
  systemInitialized = false;
  emergencyStopActive = false;
  
  // Sensor data variables
  temperature = 0.0;
  humidity = 0.0;
  pressure = 0.0;
  lightLevel = 0;
  buttonPressed = false;
  switchState = false;
  
  // Communication variables
  serialBuffer = "";
  serialCommandReady = false;
  lastSerialCommand = 0;
  
  // Debug and logging variables
  debugLevel = DEBUG_LEVEL;
  loggingEnabled = LOG_ENABLED;
  logCounter = 0;
}

/*
 * Reset global variables to initial state
 */
void resetGlobals() {
  initializeGlobals();
}

/*
 * Update system state
 */
void updateSystemState(int newState) {
  systemState = newState;
  
  // Update LED pattern based on system state
  switch (newState) {
    case SYSTEM_STATE_RUNNING:
      setLEDPattern(LED_PATTERN_NORMAL);
      break;
    case SYSTEM_STATE_ERROR:
      setLEDPattern(LED_PATTERN_ERROR);
      break;
    case SYSTEM_STATE_WARNING:
      setLEDPattern(LED_PATTERN_WARNING);
      break;
    case SYSTEM_STATE_EMERGENCY:
      setLEDPattern(LED_PATTERN_ERROR);
      break;
    default:
      setLEDPattern(LED_PATTERN_NORMAL);
      break;
  }
}

/*
 * Increment error count
 */
void incrementErrorCount() {
  errorCount++;
  lastErrorTime = millis();
  
  // Check if error count exceeds threshold
  if (errorCount >= MAX_ERROR_COUNT) {
    updateSystemState(SYSTEM_STATE_ERROR);
    if (EMERGENCY_STOP_ENABLED) {
      setEmergencyStop(true);
    }
  }
}

/*
 * Reset error count
 */
void resetErrorCount() {
  errorCount = 0;
  lastErrorTime = 0;
}

/*
 * Check if system is healthy
 */
bool isSystemHealthy() {
  // Check if error count is within limits
  if (errorCount >= MAX_ERROR_COUNT) {
    return false;
  }
  
  // Check if emergency stop is active
  if (emergencyStopActive) {
    return false;
  }
  
  // Check if system is initialized
  if (!systemInitialized) {
    return false;
  }
  
  // Check if system state is running
  if (systemState != SYSTEM_STATE_RUNNING) {
    return false;
  }
  
  return true;
}

/*
 * Set emergency stop state
 */
void setEmergencyStop(bool active) {
  emergencyStopActive = active;
  
  if (active) {
    updateSystemState(SYSTEM_STATE_EMERGENCY);
    // Turn off all outputs
    digitalWrite(STATUS_LED_PIN, LOW);
    digitalWrite(ERROR_LED_PIN, HIGH);
    digitalWrite(DEBUG_LED_PIN, LOW);
  } else {
    updateSystemState(SYSTEM_STATE_RUNNING);
    resetErrorCount();
  }
}

/*
 * Get system status string
 */
String getSystemStatusString() {
  switch (systemState) {
    case SYSTEM_STATE_INIT:
      return "INITIALIZING";
    case SYSTEM_STATE_RUNNING:
      return "RUNNING";
    case SYSTEM_STATE_ERROR:
      return "ERROR";
    case SYSTEM_STATE_WARNING:
      return "WARNING";
    case SYSTEM_STATE_MAINTENANCE:
      return "MAINTENANCE";
    case SYSTEM_STATE_EMERGENCY:
      return "EMERGENCY";
    default:
      return "UNKNOWN";
  }
}

/*
 * Get error description
 */
String getErrorDescription(int errorCode) {
  switch (errorCode) {
    case ERROR_NONE:
      return "No Error";
    case ERROR_SENSOR_FAILURE:
      return "Sensor Failure";
    case ERROR_COMMUNICATION:
      return "Communication Error";
    case ERROR_MEMORY_LOW:
      return "Low Memory";
    case ERROR_TEMPERATURE_HIGH:
      return "Temperature Too High";
    case ERROR_TEMPERATURE_LOW:
      return "Temperature Too Low";
    case ERROR_PRESSURE_HIGH:
      return "Pressure Too High";
    case ERROR_PRESSURE_LOW:
      return "Pressure Too Low";
    case ERROR_LIGHT_HIGH:
      return "Light Level Too High";
    case ERROR_LIGHT_LOW:
      return "Light Level Too Low";
    case ERROR_SYSTEM_FAULT:
      return "System Fault";
    default:
      return "Unknown Error";
  }
}

#endif // GLOBALS_H
