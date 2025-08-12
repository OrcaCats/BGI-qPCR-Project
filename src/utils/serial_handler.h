/*
 * Arduino Project Boilerplate
 * Serial Communication Handler Header
 * 
 * This file contains functions for handling serial communication,
 * including command processing and data transmission.
 * 
 * Author: Your Name
 * Date: 2024
 * Version: 1.0.0
 */

#ifndef SERIAL_HANDLER_H
#define SERIAL_HANDLER_H

#include "config.h"

// =============================================================================
// SERIAL COMMANDS
// =============================================================================

// Command types
#define CMD_HELP           "help"
#define CMD_STATUS         "status"
#define CMD_VERSION        "version"
#define CMD_RESET          "reset"
#define CMD_DEBUG          "debug"
#define CMD_LED            "led"
#define CMD_SENSOR         "sensor"
#define CMD_CONFIG         "config"
#define CMD_TEST           "test"
#define CMD_CALIBRATE      "calibrate"
#define CMD_EMERGENCY      "emergency"

// =============================================================================
// FUNCTION PROTOTYPES
// =============================================================================

void serialInit();
void processSerialCommand(String command);
void printHelp();
void printStatus();
void printVersion();
void handleLEDCommand(String command);
void handleSensorCommand(String command);
void handleConfigCommand(String command);
void handleTestCommand(String command);
void printSystemInfo();
void printPinStates();
void printSensorData();
void printConfiguration();
void sendDataPacket(String dataType, String data);

// =============================================================================
// SERIAL COMMUNICATION FUNCTIONS
// =============================================================================

/*
 * Initialize serial communication
 */
void serialInit() {
  Serial.begin(SERIAL_BAUD_RATE);
  
  // Wait for serial to be ready (only on boards with native USB)
  #ifdef ARDUINO_ARCH_SAM
    while (!Serial) {
      ; // Wait for serial port to connect
    }
  #endif
  
  Serial.println(F("Serial communication initialized"));
  Serial.println(F("Type 'help' for available commands"));
  Serial.println();
}

/*
 * Process incoming serial command
 */
void processSerialCommand(String command) {
  command.trim();
  command.toLowerCase();
  
  if (command.length() == 0) return;
  
  // Split command into parts
  int spaceIndex = command.indexOf(' ');
  String cmd = spaceIndex > 0 ? command.substring(0, spaceIndex) : command;
  String args = spaceIndex > 0 ? command.substring(spaceIndex + 1) : "";
  
  // Process command
  if (cmd == CMD_HELP) {
    printHelp();
  }
  else if (cmd == CMD_STATUS) {
    printStatus();
  }
  else if (cmd == CMD_VERSION) {
    printVersion();
  }
  else if (cmd == CMD_RESET) {
    Serial.println(F("Resetting system..."));
    // Add reset logic here
    // resetSystem();
  }
  else if (cmd == CMD_DEBUG) {
    handleDebugCommand(args);
  }
  else if (cmd == CMD_LED) {
    handleLEDCommand(args);
  }
  else if (cmd == CMD_SENSOR) {
    handleSensorCommand(args);
  }
  else if (cmd == CMD_CONFIG) {
    handleConfigCommand(args);
  }
  else if (cmd == CMD_TEST) {
    handleTestCommand(args);
  }
  else if (cmd == CMD_CALIBRATE) {
    Serial.println(F("Calibration not implemented yet"));
  }
  else if (cmd == CMD_EMERGENCY) {
    Serial.println(F("EMERGENCY STOP ACTIVATED"));
    emergencyStop();
  }
  else {
    Serial.print(F("Unknown command: "));
    Serial.println(command);
    Serial.println(F("Type 'help' for available commands"));
  }
}

/*
 * Print help information
 */
void printHelp() {
  Serial.println(F("=== Available Commands ==="));
  Serial.println(F("help          - Show this help"));
  Serial.println(F("status        - Show system status"));
  Serial.println(F("version       - Show firmware version"));
  Serial.println(F("reset         - Reset the system"));
  Serial.println(F("debug [level] - Set debug level (0-3)"));
  Serial.println(F("led [pin] [state] - Control LED"));
  Serial.println(F("sensor [type] - Read sensor data"));
  Serial.println(F("config        - Show configuration"));
  Serial.println(F("test [type]   - Run system tests"));
  Serial.println(F("calibrate     - Calibrate sensors"));
  Serial.println(F("emergency     - Emergency stop"));
  Serial.println();
}

/*
 * Print system status
 */
void printStatus() {
  Serial.println(F("=== System Status ==="));
  
  // Uptime
  unsigned long uptime = millis();
  Serial.print(F("Uptime: "));
  Serial.print(uptime / 1000);
  Serial.println(F(" seconds"));
  
  // Memory usage
  Serial.print(F("Free Memory: "));
  Serial.print(freeMemory());
  Serial.println(F(" bytes"));
  
  // LED states
  Serial.print(F("Status LED: "));
  Serial.println(digitalRead(STATUS_LED_PIN) ? F("ON") : F("OFF"));
  Serial.print(F("Error LED: "));
  Serial.println(digitalRead(ERROR_LED_PIN) ? F("ON") : F("OFF"));
  Serial.print(F("Debug LED: "));
  Serial.println(digitalRead(DEBUG_LED_PIN) ? F("ON") : F("OFF"));
  
  // Button states
  Serial.print(F("Button: "));
  Serial.println(digitalRead(BUTTON_PIN) ? F("PRESSED") : F("RELEASED"));
  Serial.print(F("Switch: "));
  Serial.println(digitalRead(SWITCH_PIN) ? F("ON") : F("OFF"));
  
  Serial.println();
}

/*
 * Print version information
 */
void printVersion() {
  Serial.println(F("=== Firmware Version ==="));
  Serial.println(F("Arduino Project Boilerplate"));
  Serial.println(F("Version: 1.0.0"));
  Serial.println(F("Build Date: 2024"));
  Serial.println(F("Author: Your Name"));
  Serial.println();
}

/*
 * Handle debug command
 */
void handleDebugCommand(String args) {
  if (args.length() == 0) {
    Serial.print(F("Current debug level: "));
    Serial.println(DEBUG_LEVEL);
    Serial.println(F("Usage: debug [0-3]"));
    return;
  }
  
  int level = args.toInt();
  if (level >= 0 && level <= 3) {
    // In a real implementation, you would update the debug level
    Serial.print(F("Debug level set to: "));
    Serial.println(level);
  } else {
    Serial.println(F("Invalid debug level. Use 0-3"));
  }
}

/*
 * Handle LED command
 */
void handleLEDCommand(String args) {
  if (args.length() == 0) {
    Serial.println(F("Usage: led [pin] [state]"));
    Serial.println(F("Pins: status, error, debug"));
    Serial.println(F("States: on, off, toggle, blink"));
    return;
  }
  
  // Parse arguments
  int spaceIndex = args.indexOf(' ');
  String pin = spaceIndex > 0 ? args.substring(0, spaceIndex) : args;
  String state = spaceIndex > 0 ? args.substring(spaceIndex + 1) : "";
  
  // Determine pin
  int pinNumber = -1;
  if (pin == "status") pinNumber = STATUS_LED_PIN;
  else if (pin == "error") pinNumber = ERROR_LED_PIN;
  else if (pin == "debug") pinNumber = DEBUG_LED_PIN;
  else {
    Serial.println(F("Invalid pin. Use: status, error, debug"));
    return;
  }
  
  // Handle state
  if (state == "on" || state == "1") {
    digitalWrite(pinNumber, HIGH);
    Serial.print(F("LED "));
    Serial.print(pin);
    Serial.println(F(" turned ON"));
  }
  else if (state == "off" || state == "0") {
    digitalWrite(pinNumber, LOW);
    Serial.print(F("LED "));
    Serial.print(pin);
    Serial.println(F(" turned OFF"));
  }
  else if (state == "toggle") {
    digitalWrite(pinNumber, !digitalRead(pinNumber));
    Serial.print(F("LED "));
    Serial.print(pin);
    Serial.println(F(" toggled"));
  }
  else if (state == "blink") {
    blinkLED(pinNumber, 5, 200);
    Serial.print(F("LED "));
    Serial.print(pin);
    Serial.println(F(" blinked"));
  }
  else {
    Serial.println(F("Invalid state. Use: on, off, toggle, blink"));
  }
}

/*
 * Handle sensor command
 */
void handleSensorCommand(String args) {
  if (args.length() == 0) {
    printSensorData();
    return;
  }
  
  if (args == "temp" || args == "temperature") {
    int tempRaw = analogRead(TEMP_SENSOR_PIN);
    Serial.print(F("Temperature (Raw): "));
    Serial.println(tempRaw);
  }
  else if (args == "light") {
    int lightRaw = analogRead(LIGHT_SENSOR_PIN);
    Serial.print(F("Light (Raw): "));
    Serial.println(lightRaw);
  }
  else if (args == "pressure") {
    int pressureRaw = analogRead(PRESSURE_SENSOR_PIN);
    Serial.print(F("Pressure (Raw): "));
    Serial.println(pressureRaw);
  }
  else if (args == "all") {
    printSensorData();
  }
  else {
    Serial.println(F("Invalid sensor. Use: temp, light, pressure, all"));
  }
}

/*
 * Handle config command
 */
void handleConfigCommand(String args) {
  if (args.length() == 0) {
    printConfiguration();
    return;
  }
  
  Serial.println(F("Configuration modification not implemented yet"));
}

/*
 * Handle test command
 */
void handleTestCommand(String args) {
  if (args.length() == 0) {
    Serial.println(F("Usage: test [led|sensor|all]"));
    return;
  }
  
  if (args == "led") {
    Serial.println(F("Running LED test..."));
    ledTestSequence();
  }
  else if (args == "sensor") {
    Serial.println(F("Running sensor test..."));
    printSensorData();
  }
  else if (args == "all") {
    Serial.println(F("Running all tests..."));
    ledTestSequence();
    delay(1000);
    printSensorData();
  }
  else {
    Serial.println(F("Invalid test. Use: led, sensor, all"));
  }
}

/*
 * Print sensor data
 */
void printSensorData() {
  Serial.println(F("=== Sensor Data ==="));
  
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
  
  // Button and switch
  Serial.print(F("Button: "));
  Serial.println(digitalRead(BUTTON_PIN) ? F("PRESSED") : F("RELEASED"));
  Serial.print(F("Switch: "));
  Serial.println(digitalRead(SWITCH_PIN) ? F("ON") : F("OFF"));
  
  Serial.println();
}

/*
 * Print configuration
 */
void printConfiguration() {
  Serial.println(F("=== Configuration ==="));
  Serial.print(F("Serial Baud Rate: "));
  Serial.println(SERIAL_BAUD_RATE);
  Serial.print(F("Main Loop Delay: "));
  Serial.print(MAIN_LOOP_DELAY);
  Serial.println(F(" ms"));
  Serial.print(F("Status LED Interval: "));
  Serial.print(STATUS_LED_INTERVAL);
  Serial.println(F(" ms"));
  Serial.print(F("Debug Enabled: "));
  Serial.println(DEBUG_ENABLED ? F("Yes") : F("No"));
  Serial.print(F("Debug Level: "));
  Serial.println(DEBUG_LEVEL);
  Serial.println();
}

/*
 * Send data packet in a structured format
 */
void sendDataPacket(String dataType, String data) {
  Serial.print(F("DATA:"));
  Serial.print(dataType);
  Serial.print(F(":"));
  Serial.print(millis());
  Serial.print(F(":"));
  Serial.println(data);
}

/*
 * Send sensor data packet
 */
void sendSensorData(String sensorType, float value, String unit) {
  String data = String(value, 2) + "," + unit;
  sendDataPacket("SENSOR_" + sensorType, data);
}

/*
 * Send status data packet
 */
void sendStatusData(String status, String details) {
  String data = status + "," + details;
  sendDataPacket("STATUS", data);
}

/*
 * Send error data packet
 */
void sendErrorData(String error, String details) {
  String data = error + "," + details;
  sendDataPacket("ERROR", data);
}

#endif // SERIAL_HANDLER_H
