/*
 * Arduino Project Boilerplate
 * LED Control Utilities Header
 * 
 * This file contains functions for controlling LEDs and status
 * indicators on the Arduino board.
 * 
 * Author: Your Name
 * Date: 2024
 * Version: 1.0.0
 */

#ifndef LED_CONTROL_H
#define LED_CONTROL_H

#include "config.h"

// =============================================================================
// LED PATTERNS
// =============================================================================

// LED blink patterns
#define LED_PATTERN_NORMAL     0  // Normal operation
#define LED_PATTERN_ERROR      1  // Error condition
#define LED_PATTERN_WARNING    2  // Warning condition
#define LED_PATTERN_DEBUG      3  // Debug mode
#define LED_PATTERN_BOOT       4  // Boot sequence
#define LED_PATTERN_UPDATE     5  // Update in progress

// =============================================================================
// FUNCTION PROTOTYPES
// =============================================================================

void ledInit();
void blinkLED(int pin, int count, int delayMs);
void setLEDPattern(int pattern);
void updateLEDPattern();
void setStatusLED(bool state);
void setErrorLED(bool state);
void setDebugLED(bool state);
void toggleStatusLED();
void toggleErrorLED();
void toggleDebugLED();
void ledTestSequence();

// =============================================================================
// GLOBAL VARIABLES
// =============================================================================

extern unsigned long lastLEDUpdate;
extern int currentLEDPattern;
extern bool statusLEDState;
extern bool errorLEDState;
extern bool debugLEDState;

// =============================================================================
// LED CONTROL FUNCTIONS
// =============================================================================

/*
 * Initialize LED control system
 */
void ledInit() {
  // Set pin modes
  pinMode(STATUS_LED_PIN, OUTPUT);
  pinMode(ERROR_LED_PIN, OUTPUT);
  pinMode(DEBUG_LED_PIN, OUTPUT);
  
  // Initialize LED states
  digitalWrite(STATUS_LED_PIN, LOW);
  digitalWrite(ERROR_LED_PIN, LOW);
  digitalWrite(DEBUG_LED_PIN, LOW);
  
  // Initialize variables
  lastLEDUpdate = 0;
  currentLEDPattern = LED_PATTERN_NORMAL;
  statusLEDState = false;
  errorLEDState = false;
  debugLEDState = false;
  
  // Run boot sequence
  ledTestSequence();
}

/*
 * Blink an LED a specified number of times
 */
void blinkLED(int pin, int count, int delayMs) {
  for (int i = 0; i < count; i++) {
    digitalWrite(pin, HIGH);
    delay(delayMs);
    digitalWrite(pin, LOW);
    if (i < count - 1) { // Don't delay after last blink
      delay(delayMs);
    }
  }
}

/*
 * Set LED pattern for status indication
 */
void setLEDPattern(int pattern) {
  currentLEDPattern = pattern;
  lastLEDUpdate = millis();
  
  // Reset all LEDs
  digitalWrite(STATUS_LED_PIN, LOW);
  digitalWrite(ERROR_LED_PIN, LOW);
  digitalWrite(DEBUG_LED_PIN, LOW);
  
  // Set initial state based on pattern
  switch (pattern) {
    case LED_PATTERN_NORMAL:
      // Status LED will blink normally
      break;
      
    case LED_PATTERN_ERROR:
      digitalWrite(ERROR_LED_PIN, HIGH);
      break;
      
    case LED_PATTERN_WARNING:
      digitalWrite(ERROR_LED_PIN, HIGH);
      digitalWrite(STATUS_LED_PIN, HIGH);
      break;
      
    case LED_PATTERN_DEBUG:
      digitalWrite(DEBUG_LED_PIN, HIGH);
      break;
      
    case LED_PATTERN_BOOT:
      // Boot pattern will be handled by updateLEDPattern
      break;
      
    case LED_PATTERN_UPDATE:
      digitalWrite(STATUS_LED_PIN, HIGH);
      digitalWrite(DEBUG_LED_PIN, HIGH);
      break;
  }
}

/*
 * Update LED pattern based on current pattern and timing
 */
void updateLEDPattern() {
  unsigned long currentTime = millis();
  
  switch (currentLEDPattern) {
    case LED_PATTERN_NORMAL:
      // Normal status LED blinking
      if (currentTime - lastLEDUpdate >= STATUS_LED_INTERVAL) {
        statusLEDState = !statusLEDState;
        digitalWrite(STATUS_LED_PIN, statusLEDState ? HIGH : LOW);
        lastLEDUpdate = currentTime;
      }
      break;
      
    case LED_PATTERN_ERROR:
      // Error LED blinking rapidly
      if (currentTime - lastLEDUpdate >= ERROR_LED_INTERVAL) {
        errorLEDState = !errorLEDState;
        digitalWrite(ERROR_LED_PIN, errorLEDState ? HIGH : LOW);
        lastLEDUpdate = currentTime;
      }
      break;
      
    case LED_PATTERN_WARNING:
      // Warning: both status and error LEDs blinking alternately
      if (currentTime - lastLEDUpdate >= 500) {
        statusLEDState = !statusLEDState;
        errorLEDState = !statusLEDState; // Opposite of status LED
        digitalWrite(STATUS_LED_PIN, statusLEDState ? HIGH : LOW);
        digitalWrite(ERROR_LED_PIN, errorLEDState ? HIGH : LOW);
        lastLEDUpdate = currentTime;
      }
      break;
      
    case LED_PATTERN_DEBUG:
      // Debug LED blinking rapidly
      if (currentTime - lastLEDUpdate >= DEBUG_LED_INTERVAL) {
        debugLEDState = !debugLEDState;
        digitalWrite(DEBUG_LED_PIN, debugLEDState ? HIGH : LOW);
        lastLEDUpdate = currentTime;
      }
      break;
      
    case LED_PATTERN_BOOT:
      // Boot sequence: all LEDs on, then off
      if (currentTime - lastLEDUpdate < 1000) {
        digitalWrite(STATUS_LED_PIN, HIGH);
        digitalWrite(ERROR_LED_PIN, HIGH);
        digitalWrite(DEBUG_LED_PIN, HIGH);
      } else if (currentTime - lastLEDUpdate < 2000) {
        digitalWrite(STATUS_LED_PIN, LOW);
        digitalWrite(ERROR_LED_PIN, LOW);
        digitalWrite(DEBUG_LED_PIN, LOW);
      } else {
        // Boot sequence complete, switch to normal pattern
        setLEDPattern(LED_PATTERN_NORMAL);
      }
      break;
      
    case LED_PATTERN_UPDATE:
      // Update pattern: alternating status and debug LEDs
      if (currentTime - lastLEDUpdate >= 200) {
        statusLEDState = !statusLEDState;
        debugLEDState = !statusLEDState;
        digitalWrite(STATUS_LED_PIN, statusLEDState ? HIGH : LOW);
        digitalWrite(DEBUG_LED_PIN, debugLEDState ? HIGH : LOW);
        lastLEDUpdate = currentTime;
      }
      break;
  }
}

/*
 * Set status LED state
 */
void setStatusLED(bool state) {
  statusLEDState = state;
  digitalWrite(STATUS_LED_PIN, state ? HIGH : LOW);
}

/*
 * Set error LED state
 */
void setErrorLED(bool state) {
  errorLEDState = state;
  digitalWrite(ERROR_LED_PIN, state ? HIGH : LOW);
}

/*
 * Set debug LED state
 */
void setDebugLED(bool state) {
  debugLEDState = state;
  digitalWrite(DEBUG_LED_PIN, state ? HIGH : LOW);
}

/*
 * Toggle status LED
 */
void toggleStatusLED() {
  statusLEDState = !statusLEDState;
  digitalWrite(STATUS_LED_PIN, statusLEDState ? HIGH : LOW);
}

/*
 * Toggle error LED
 */
void toggleErrorLED() {
  errorLEDState = !errorLEDState;
  digitalWrite(ERROR_LED_PIN, errorLEDState ? HIGH : LOW);
}

/*
 * Toggle debug LED
 */
void toggleDebugLED() {
  debugLEDState = !debugLEDState;
  digitalWrite(DEBUG_LED_PIN, debugLEDState ? HIGH : LOW);
}

/*
 * Run LED test sequence
 */
void ledTestSequence() {
  Serial.println(F("Running LED test sequence..."));
  
  // Test each LED individually
  Serial.println(F("Testing Status LED..."));
  blinkLED(STATUS_LED_PIN, 3, 200);
  delay(500);
  
  Serial.println(F("Testing Error LED..."));
  blinkLED(ERROR_LED_PIN, 3, 200);
  delay(500);
  
  Serial.println(F("Testing Debug LED..."));
  blinkLED(DEBUG_LED_PIN, 3, 200);
  delay(500);
  
  // Test all LEDs together
  Serial.println(F("Testing all LEDs..."));
  digitalWrite(STATUS_LED_PIN, HIGH);
  digitalWrite(ERROR_LED_PIN, HIGH);
  digitalWrite(DEBUG_LED_PIN, HIGH);
  delay(1000);
  
  digitalWrite(STATUS_LED_PIN, LOW);
  digitalWrite(ERROR_LED_PIN, LOW);
  digitalWrite(DEBUG_LED_PIN, LOW);
  
  Serial.println(F("LED test sequence complete"));
}

/*
 * Show system status through LED pattern
 */
void showSystemStatus(int status) {
  switch (status) {
    case 0: // OK
      setLEDPattern(LED_PATTERN_NORMAL);
      break;
      
    case 1: // Warning
      setLEDPattern(LED_PATTERN_WARNING);
      break;
      
    case 2: // Error
      setLEDPattern(LED_PATTERN_ERROR);
      break;
      
    case 3: // Debug
      setLEDPattern(LED_PATTERN_DEBUG);
      break;
      
    case 4: // Updating
      setLEDPattern(LED_PATTERN_UPDATE);
      break;
      
    default:
      setLEDPattern(LED_PATTERN_NORMAL);
      break;
  }
}

/*
 * Create a custom LED pattern
 */
void createCustomPattern(int statusPin, int errorPin, int debugPin, 
                        int statusPattern, int errorPattern, int debugPattern) {
  // This function allows for custom LED patterns
  // statusPattern, errorPattern, debugPattern can be:
  // 0 = OFF, 1 = ON, 2 = BLINK_SLOW, 3 = BLINK_FAST
  
  // Implementation would depend on specific requirements
  // For now, just set basic states
  if (statusPattern == 0) digitalWrite(statusPin, LOW);
  else if (statusPattern == 1) digitalWrite(statusPin, HIGH);
  
  if (errorPattern == 0) digitalWrite(errorPin, LOW);
  else if (errorPattern == 1) digitalWrite(errorPin, HIGH);
  
  if (debugPattern == 0) digitalWrite(debugPin, LOW);
  else if (debugPattern == 1) digitalWrite(debugPin, HIGH);
}

#endif // LED_CONTROL_H
