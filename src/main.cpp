#include <Arduino.h>

// Define a structure to hold LED control data
struct LedControl {
  int potPin;       // Potentiometer pin
  int ledPin;       // LED pin
  int switchPin;    // Switch pin
  int potValue;     // Raw ADC value
  int ledValue;     // PWM duty cycle
  bool ledOn;       // Flag to indicate LED ON/OFF
  unsigned long lastUpdate; // For non-blocking timing
  int interval;     // Update interval (ms)
};

// Create an instance
LedControl ledCtrl = {
  .potPin = 34,
  .ledPin = 2,
  .switchPin = 13, // Example switch pin
  .potValue = 0,
  .ledValue = 0,
  .ledOn = false,
  .lastUpdate = 0,
  .interval = 20
};

void setup() {
  // Configure PWM channel
  ledcSetup(0, 10000, 12);          // channel 0, 10kHz, 12-bit resolution
  ledcAttachPin(ledCtrl.ledPin, 0); // attach LED pin to channel 0

  // Configure switch pin
  pinMode(ledCtrl.switchPin, INPUT_PULLUP); // active LOW switch

  // Initialize Serial Monitor
  Serial.begin(115200);
}

void loop() {
  unsigned long now = millis();

  // Non-blocking update check
  if (now - ledCtrl.lastUpdate >= ledCtrl.interval) {
    ledCtrl.lastUpdate = now;

    // -------------------
    // Read switch (active LOW)
    // -------------------
    int switchState = digitalRead(ledCtrl.switchPin);
    ledCtrl.ledOn = (switchState == LOW); // LED ON only while button is pressed

    // -------------------
    // Read potentiometer
    // -------------------
    ledCtrl.potValue = analogRead(ledCtrl.potPin);
    ledCtrl.ledValue = constrain(ledCtrl.potValue, 0, 4095);

    // -------------------
    // Update LED PWM
    // -------------------
    if (ledCtrl.ledOn) {
      ledcWrite(0, ledCtrl.ledValue); // Adjust brightness
    } else {
      ledcWrite(0, 0); // Force LED OFF
    }

    // -------------------
    // Print values every 1s
    // -------------------
    static unsigned long lastPrintTime = 0;
    if (now - lastPrintTime >= 1000) {
      lastPrintTime = now;
      Serial.print("Switch: ");
      Serial.print(ledCtrl.ledOn ? "ON" : "OFF");
      Serial.print(" | ADC Value: ");
      Serial.println(ledCtrl.potValue);
    }
  }
}
