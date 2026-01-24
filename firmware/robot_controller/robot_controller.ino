#include "config.h"
#include "motors.h"
// #include "navigation.h"
// #include "sensors/ultrasonic.h"

// --- SETUP ---
void setup() {
    Serial.begin(9600);
    initMotors();

    // DO NOT initialize sensors for motor test
    // initUltrasonic();
}

// --- LOOP ---
void loop() {

    // 1️⃣ Move forward
    Serial.println("Forward");
    moveForward(MAX_SPEED);
    delay(2000);

    // 2️⃣ Stop
    Serial.println("Stop");
    stopMotors();
    delay(1000);

    // 3️⃣ Turn left
    Serial.println("Turn Left");
    turnLeft(TURN_SPEED);
    delay(1500);

    // 4️⃣ Stop
    stopMotors();
    delay(1000);

    // 5️⃣ Turn right
    Serial.println("Turn Right");
    turnRight(TURN_SPEED);
    delay(1500);

    // 6️⃣ Stop
    stopMotors();
    delay(2000);
}
