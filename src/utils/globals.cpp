/*
 * Arduino Project Boilerplate
 * Global Variables Implementation
 * 
 * This file contains the actual definitions of global variables
 * declared as extern in globals.h
 * 
 * Author: Your Name
 * Date: 2024
 * Version: 1.0.0
 */

#include "globals.h"

// =============================================================================
// GLOBAL VARIABLE DEFINITIONS
// =============================================================================

// LED control variables
unsigned long lastLEDUpdate = 0;
int currentLEDPattern = 0;
bool statusLEDState = false;
bool errorLEDState = false;
bool debugLEDState = false;

// Timing variables
unsigned long lastBlinkTime = 0;
unsigned long lastSerialTime = 0;
unsigned long lastSensorRead = 0;
unsigned long lastLogTime = 0;
unsigned long lastDebugTime = 0;

// System state variables
int systemState = SYSTEM_STATE_INIT;
int errorCount = 0;
unsigned long lastErrorTime = 0;
bool systemInitialized = false;
bool emergencyStopActive = false;

// Sensor data variables
float temperature = 0.0;
float humidity = 0.0;
float pressure = 0.0;
int lightLevel = 0;
bool buttonPressed = false;
bool switchState = false;

// Communication variables
String serialBuffer = "";
bool serialCommandReady = false;
unsigned long lastSerialCommand = 0;

// Debug and logging variables
int debugLevel = DEBUG_LEVEL;
bool loggingEnabled = LOG_ENABLED;
unsigned long logCounter = 0;
