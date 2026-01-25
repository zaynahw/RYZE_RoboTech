#include "ir.h"

const int irSensorPin = 35; // Connect OUT pin to GPIO 14
const int ledPin = 2;       // Onboard LED to indicate detection

void initIr() {
  pinMode(irSensorPin, INPUT); // Set IR sensor pin as input
  pinMode(ledPin, OUTPUT);     // Set LED pin as output
}

void ir_loop() {
  int sensorState = digitalRead(irSensorPin); // Read the sensor

  if (sensorState == LOW) {
    // Sensor detects black (surface absorbs IR)
    // Serial.println("Black Line Detected");
    digitalWrite(ledPin, HIGH); // Turn on LED
  } else {
    // Sensor detects white/background (surface reflects IR)
    // Serial.println("White Surface");
    digitalWrite(ledPin, LOW);  // Turn off LED
  }
  delay(50); // Small delay for stability
}

bool getBlack() {
  int sensorState = digitalRead(irSensorPin); // Read the sensor

  if (sensorState == LOW) {
    digitalWrite(ledPin, LOW); // Turn off LED
    return true;
  } 
  digitalWrite(ledPin, HIGH);  // Turn on LED
  return false;
}