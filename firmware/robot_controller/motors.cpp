#include "motors.h"
#include "config.h"
#include <Arduino.h>

void initMotors() {
    // R motor
    pinMode(LEFT_IN1, OUTPUT);
    pinMode(LEFT_IN2, OUTPUT);
    pinMode(LEFT_ENA, OUTPUT);

    // L motor
    pinMode(RIGHT_IN3, OUTPUT);
    pinMode(RIGHT_IN4, OUTPUT);
    pinMode(RIGHT_ENB, OUTPUT);
}

void moveForward(int speed) {
    // R motor forward
    digitalWrite(LEFT_IN1, HIGH);
    digitalWrite(LEFT_IN2, LOW);
    analogWrite(LEFT_ENA, speed);

    // L motor forward
    digitalWrite(RIGHT_IN3, LOW);
    digitalWrite(RIGHT_IN4, HIGH);
    analogWrite(RIGHT_ENB, speed);
}

void moveBackward(int speed) {
    // R motor backward
    digitalWrite(LEFT_IN1, LOW);
    digitalWrite(LEFT_IN2, HIGH);
    analogWrite(LEFT_ENA, speed);

    // L motor backward
    digitalWrite(RIGHT_IN3, HIGH);
    digitalWrite(RIGHT_IN4, LOW);
    analogWrite(RIGHT_ENB, speed);
}

void turnLeft(int speed) {
    // R motor slower/backward
    digitalWrite(LEFT_IN1, LOW);
    digitalWrite(LEFT_IN2, HIGH);
    analogWrite(LEFT_ENA, speed);

    // L motor forward
    digitalWrite(RIGHT_IN3, LOW);
    digitalWrite(RIGHT_IN4, HIGH);
    analogWrite(RIGHT_ENB, speed);
}

void turnRight(int speed) {
    // R motor forward
    digitalWrite(LEFT_IN1, HIGH);
    digitalWrite(LEFT_IN2, LOW);
    analogWrite(LEFT_ENA, speed);

    // L motor slower/backward
    digitalWrite(RIGHT_IN3, HIGH);
    digitalWrite(RIGHT_IN4, LOW);
    analogWrite(RIGHT_ENB, speed);
}

void stopMotors() {
    analogWrite(LEFT_ENA, 0);
    analogWrite(RIGHT_ENB, 0);
    digitalWrite(LEFT_IN1, LOW);
    digitalWrite(LEFT_IN2, LOW);
    digitalWrite(RIGHT_IN3, LOW);
    digitalWrite(RIGHT_IN4, LOW);
}
