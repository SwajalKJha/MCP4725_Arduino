#include <Wire.h>
#include <Adafruit_MCP4725.h>

Adafruit_MCP4725 dac;

const float VREF = 3.374;               // DAC VCC
const float MAX_OUTPUT_MV = 50.0;     // Max output voltage
const uint16_t MAX_DAC_VALUE = 4095;  // 12-bit DAC

String inputString = "";      // Serial input buffer
bool inputComplete = false;   // Flag for new input
float last_mV = 0.0;          // Stores last valid output

void setup() {
  Serial.begin(9600);
  Wire.begin();  // SDA = A4, SCL = A5 on UNO

  if (!dac.begin(0x60)) {
    Serial.println("Failed to find MCP4725. Check wiring.");
    while (1);
  }

  Serial.println("MCP4725 DAC ready.");
  Serial.println("Enter output voltage in mV (0–50):");
}

void loop() {
  // Only act when a full line is received
  if (inputComplete) {
    float input_mV = inputString.toFloat();

    if (input_mV >= 0.0 && input_mV <= MAX_OUTPUT_MV) {
      last_mV = input_mV;

      uint16_t dac_value = (last_mV / (VREF * 1000.0)) * MAX_DAC_VALUE;
      dac.setVoltage(dac_value, false);

      Serial.print("Output set to: ");
      Serial.print(last_mV, 2);
      Serial.println(" mV");
    } else {
      Serial.println("Invalid input. Enter 0–50 mV.");
    }

    inputString = "";
    inputComplete = false;
  }
}

// Runs automatically when serial data is received
void serialEvent() {
  while (Serial.available()) {
    char inChar = (char)Serial.read();

    // End of line received
    if (inChar == '\n' || inChar == '\r') {
      if (inputString.length() > 0) {
        inputComplete = true;
      }
    } else {
      inputString += inChar;
    }
  }
}