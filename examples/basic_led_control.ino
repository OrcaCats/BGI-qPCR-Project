/*
 * Arduino Project Boilerplate
 * Basic LED Control Example
 * 
 * This example demonstrates basic LED control functionality
 * using the boilerplate utilities.
 * 
 * Hardware Required:
 * - Arduino board (UNO, Nano, Mega, etc.)
 * - 3 LEDs (or use built-in LED for status)
 * - 3 resistors (220Ω) if using external LEDs
 * - Breadboard and jumper wires
 * 
 * Connections:
 * - Status LED: Pin 13 (built-in LED on most boards)
 * - Error LED: Pin 12
 * - Debug LED: Pin 11
 * 
 * Author: Your Name
 * Date: 2024
 * Version: 1.0.0
 */

#include "../src/config.h"
#include "../src/utils/globals.h"
#include "../src/utils/led_control.h"
#include "../src/utils/serial_handler.h"
#include "../src/utils/debug.h"

// =============================================================================
// SETUP FUNCTION
// =============================================================================

void setup() {
  // Initialize serial communication
  Serial.begin(SERIAL_BAUD_RATE);
  Serial.println(F("=== Basic LED Control Example ==="));
  
  // Initialize global variables
  initializeGlobals();
  
  // Initialize LED control system
  ledInit();
  
  // Initialize debug system
  debugInit();
  
  // Set system state to running
  updateSystemState(SYSTEM_STATE_RUNNING);
  systemInitialized = true;
  
  Serial.println(F("System initialized successfully"));
  Serial.println(F("Type 'help' for available commands"));
  Serial.println();
}

// =============================================================================
// MAIN LOOP
// =============================================================================

void loop() {
  // Handle serial commands
  if (Serial.available()) {
    String command = Serial.readStringUntil('\n');
    command.trim();
    
    if (command.length() > 0) {
      processSerialCommand(command);
    }
  }
  
  // Update LED patterns
  updateLEDPattern();
  
  // Print status every 10 seconds
  static unsigned long lastStatusTime = 0;
  if (millis() - lastStatusTime >= 10000) {
    printStatus();
    lastStatusTime = millis();
  }
  
  // Small delay to prevent overwhelming the system
  delay(MAIN_LOOP_DELAY);
}

// =============================================================================
// CUSTOM FUNCTIONS
// =============================================================================

/*
 * Demonstrate different LED patterns
 */
void demonstrateLEDPatterns() {
  Serial.println(F("Demonstrating LED patterns..."));
  
  // Normal pattern
  Serial.println(F("1. Normal pattern"));
  setLEDPattern(LED_PATTERN_NORMAL);
  delay(3000);
  
  // Warning pattern
  Serial.println(F("2. Warning pattern"));
  setLEDPattern(LED_PATTERN_WARNING);
  delay(3000);
  
  // Error pattern
  Serial.println(F("3. Error pattern"));
  setLEDPattern(LED_PATTERN_ERROR);
  delay(3000);
  
  // Debug pattern
  Serial.println(F("4. Debug pattern"));
  setLEDPattern(LED_PATTERN_DEBUG);
  delay(3000);
  
  // Update pattern
  Serial.println(F("5. Update pattern"));
  setLEDPattern(LED_PATTERN_UPDATE);
  delay(3000);
  
  // Back to normal
  Serial.println(F("Returning to normal pattern"));
  setLEDPattern(LED_PATTERN_NORMAL);
}

/*
 * Test individual LED control
 */
void testIndividualLEDs() {
  Serial.println(F("Testing individual LEDs..."));
  
  // Test status LED
  Serial.println(F("Testing Status LED"));
  blinkLED(STATUS_LED_PIN, 3, 200);
  delay(1000);
  
  // Test error LED
  Serial.println(F("Testing Error LED"));
  blinkLED(ERROR_LED_PIN, 3, 200);
  delay(1000);
  
  // Test debug LED
  Serial.println(F("Testing Debug LED"));
  blinkLED(DEBUG_LED_PIN, 3, 200);
  delay(1000);
  
  // Test all LEDs together
  Serial.println(F("Testing all LEDs together"));
  digitalWrite(STATUS_LED_PIN, HIGH);
  digitalWrite(ERROR_LED_PIN, HIGH);
  digitalWrite(DEBUG_LED_PIN, HIGH);
  delay(2000);
  
  digitalWrite(STATUS_LED_PIN, LOW);
  digitalWrite(ERROR_LED_PIN, LOW);
  digitalWrite(DEBUG_LED_PIN, LOW);
  
  Serial.println(F("LED test complete"));
}

/*
 * Interactive LED control
 */
void interactiveLEDControl() {
  Serial.println(F("Interactive LED Control"));
  Serial.println(F("Commands:"));
  Serial.println(F("  'status on/off' - Control status LED"));
  Serial.println(F("  'error on/off' - Control error LED"));
  Serial.println(F("  'debug on/off' - Control debug LED"));
  Serial.println(F("  'all on/off' - Control all LEDs"));
  Serial.println(F("  'pattern [0-5]' - Set LED pattern"));
  Serial.println(F("  'demo' - Run LED pattern demonstration"));
  Serial.println(F("  'test' - Run LED test sequence"));
  Serial.println(F("  'exit' - Exit interactive mode"));
  Serial.println();
  
  while (true) {
    if (Serial.available()) {
      String command = Serial.readStringUntil('\n');
      command.trim();
      command.toLowerCase();
      
      if (command == "exit") {
        break;
      }
      else if (command.startsWith("status ")) {
        String state = command.substring(7);
        if (state == "on") {
          setStatusLED(true);
          Serial.println(F("Status LED turned ON"));
        } else if (state == "off") {
          setStatusLED(false);
          Serial.println(F("Status LED turned OFF"));
        }
      }
      else if (command.startsWith("error ")) {
        String state = command.substring(6);
        if (state == "on") {
          setErrorLED(true);
          Serial.println(F("Error LED turned ON"));
        } else if (state == "off") {
          setErrorLED(false);
          Serial.println(F("Error LED turned OFF"));
        }
      }
      else if (command.startsWith("debug ")) {
        String state = command.substring(6);
        if (state == "on") {
          setDebugLED(true);
          Serial.println(F("Debug LED turned ON"));
        } else if (state == "off") {
          setDebugLED(false);
          Serial.println(F("Debug LED turned OFF"));
        }
      }
      else if (command.startsWith("all ")) {
        String state = command.substring(4);
        if (state == "on") {
          setStatusLED(true);
          setErrorLED(true);
          setDebugLED(true);
          Serial.println(F("All LEDs turned ON"));
        } else if (state == "off") {
          setStatusLED(false);
          setErrorLED(false);
          setDebugLED(false);
          Serial.println(F("All LEDs turned OFF"));
        }
      }
      else if (command.startsWith("pattern ")) {
        int pattern = command.substring(8).toInt();
        if (pattern >= 0 && pattern <= 5) {
          setLEDPattern(pattern);
          Serial.print(F("LED pattern set to: "));
          Serial.println(pattern);
        } else {
          Serial.println(F("Invalid pattern. Use 0-5"));
        }
      }
      else if (command == "demo") {
        demonstrateLEDPatterns();
      }
      else if (command == "test") {
        testIndividualLEDs();
      }
      else if (command.length() > 0) {
        Serial.println(F("Unknown command. Type 'exit' to quit."));
      }
    }
    
    // Update LED patterns
    updateLEDPattern();
    delay(10);
  }
  
  Serial.println(F("Exiting interactive mode"));
  setLEDPattern(LED_PATTERN_NORMAL);
}
