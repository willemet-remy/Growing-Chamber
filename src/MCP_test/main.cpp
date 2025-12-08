#include <Wire.h>
#include <Adafruit_MCP23X17.h>

#define ARDUINO_BLINK_PIN 46    // or LED_BUILTIN

Adafruit_MCP23X17 mcp;

void setup() {
  Serial.begin(115200);
  delay(2000);

  Serial.println("Initiation");
  // Initialize I2C
  Wire.begin(); // Normally find automaticly A4 and A5 11,12   

  for (byte address = 1; address < 127; address++) {
    Wire.beginTransmission(address);
    if (Wire.endTransmission() == 0) {
      Serial.print("Found device at 0x");
      Serial.println(address, HEX);
    }
  }
  Serial.println("Starting MCP23X17...");

  // Configure all pins as OUTPUT and set LOW
  mcp.begin_I2C();
  for (int i = 0; i < 16; i++) {
    mcp.pinMode(i, OUTPUT);
    mcp.digitalWrite(i, HIGH);
  }

  Serial.println("All pins configured as OUTPUT");
}

void loop() {
  for (int pin = 0; pin < 25; pin++) {
    Serial.print("Turning ON pin: ");
    Serial.println(pin);

    digitalWrite(ARDUINO_BLINK_PIN, HIGH);  // blink Arduino pin at same time

    mcp.digitalWrite(pin, HIGH);   // turn ON
    delay(2000);                  // 2 seconds

    digitalWrite(ARDUINO_BLINK_PIN, LOW);

    mcp.digitalWrite(pin, LOW);    // turn OFF
    delay(500);                    // short pause
  }
}
