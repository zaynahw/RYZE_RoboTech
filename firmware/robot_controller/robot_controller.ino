#include "config.h"
#include "motors.h"
#include "ultrasonic.h"

// #include "navigation.h"
// #include "sensors/ultrasonic.h"

void setup() {
    Serial.begin(9600);
    initMotors();

    // DO NOT initialize sensors for motor test
    initUltrasonic();
}

void loop() {

    float dist = readUltrasonic();
    Serial.println("The distance is " + dist + "cm")
    delay(100)
    // Serial.println("Forward");
    // moveForward(MAX_SPEED);
    // delay(2000);

    // Serial.println("Stop");
    // stopMotors();
    // delay(1000);

    // Serial.println("Turn Left");
    // turnLeft(TURN_SPEED);
    // delay(1500);

    // stopMotors();
    // delay(1000);

    // Serial.println("Turn Right");
    // turnRight(TURN_SPEED);
    // delay(1500);

    // stopMotors();
    // delay(2000);


}
