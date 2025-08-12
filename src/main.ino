/*
 * Arduino Project Boilerplate
 * Main Sketch
 * 
 * This is the main Arduino sketch that serves as the entry point
 * for your Arduino-based project.
 * 
 * Author: Your Name
 * Date: 2024
 * Version: 1.0.0
 */

#include "config.h"
#include "utils/debug.h"
#include "utils/led_control.h"
#include "utils/serial_handler.h"

// Global variables
unsigned long lastBlinkTime = 0;
unsigned long lastSerialTime = 0;
bool ledState = false;
int counter = 0;

// Function prototypes
void setupPins();
void setupSerial();
void setupSensors();
void handleSerialCommands();
void updateStatusLED();
void processMainLoop();

/*
 * Setup function - runs once when Arduino starts
 */
void setup() {
  // Initialize pins
  setupPins();
  
  // Initialize serial communication
  setupSerial();
  
  // Initialize sensors and other hardware
  setupSensors();
  
  // Initial status indication
  blinkLED(STATUS_LED_PIN, 3, 200);
  
  // Print startup message
  Serial.println(F("=== Arduino Project Boilerplate ==="));
  Serial.println(F("System initialized successfully"));
  Serial.println(F("Type 'help' for available commands"));
  Serial.println();
}

/*
 * Main loop function - runs continuously
 */
void loop() {
  // Handle serial commands
  handleSerialCommands();
  
  // Update status LED
  updateStatusLED();
  
  // Main processing loop
  processMainLoop();
  
  // Small delay to prevent overwhelming the system
  delay(MAIN_LOOP_DELAY);
}

/*
 * Initialize all pins
 */
void setupPins() {
  // Set pin modes
  pinMode(STATUS_LED_PIN, OUTPUT);
  pinMode(ERROR_LED_PIN, OUTPUT);
  
  // Initialize digital pins
  digitalWrite(STATUS_LED_PIN, LOW);
  digitalWrite(ERROR_LED_PIN, LOW);
  
  // Initialize analog pins if needed
  // analogReference(DEFAULT);
}

/*
 * Initialize serial communication
 */
void setupSerial() {
  Serial.begin(SERIAL_BAUD_RATE);
  
  // Wait for serial to be ready (only on boards with native USB)
  #ifdef ARDUINO_ARCH_SAM
    while (!Serial) {
      ; // Wait for serial port to connect
    }
  #endif
}

/*
 * Initialize sensors and other hardware
 */
void setupSensors() {
  // Add your sensor initialization code here
  // Example:
  // sensor.begin();
  // sensor.setResolution(12);
  
  Serial.println(F("Sensors initialized"));
}

/*
 * Handle incoming serial commands
 */
void handleSerialCommands() {
  if (Serial.available()) {
    String command = Serial.readStringUntil('\n');
    command.trim();
    
    if (command.length() > 0) {
      processSerialCommand(command);
    }
  }
}

/*
 * Update status LED with blinking pattern
 */
void updateStatusLED() {
  unsigned long currentTime = millis();
  
  if (currentTime - lastBlinkTime >= STATUS_LED_INTERVAL) {
    ledState = !ledState;
    digitalWrite(STATUS_LED_PIN, ledState ? HIGH : LOW);
    lastBlinkTime = currentTime;
  }
}

/*
 * Main processing loop - add your main logic here
 */
void processMainLoop() {
  // Add your main processing logic here
  // Example: read sensors, process data, control outputs
  
  // Example: Print counter every 5 seconds
  unsigned long currentTime = millis();
  if (currentTime - lastSerialTime >= 5000) {
    Serial.print(F("Counter: "));
    Serial.println(counter++);
    lastSerialTime = currentTime;
  }
}

/*
 * Emergency stop function
 */
void emergencyStop() {
  // Turn off all outputs
  digitalWrite(STATUS_LED_PIN, LOW);
  digitalWrite(ERROR_LED_PIN, HIGH);
  
  // Stop all motors, heaters, etc.
  // Add your emergency stop code here
  
  Serial.println(F("EMERGENCY STOP ACTIVATED"));
  
  // Infinite loop to prevent further execution
  while (true) {
    // Blink error LED rapidly
    digitalWrite(ERROR_LED_PIN, !digitalRead(ERROR_LED_PIN));
    delay(100);
  }
}
