#include "motors.h"
#include "config.h"
#include <Arduino.h>

void initMotors() {
    pinMode(LEFT_DIR_PIN, OUTPUT);
    pinMode(LEFT_PWM_PIN, OUTPUT);
    pinMode(RIGHT_DIR_PIN, OUTPUT);
    pinMode(RIGHT_PWM_PIN, OUTPUT);
}

void moveForward(int speed) {
    digitalWrite(LEFT_DIR_PIN, HIGH);
    digitalWrite(RIGHT_DIR_PIN, HIGH);
    analogWrite(LEFT_PWM_PIN, speed);
    analogWrite(RIGHT_PWM_PIN, speed);
}

void moveBackward(int speed) {
    digitalWrite(LEFT_DIR_PIN, LOW);
    digitalWrite(RIGHT_DIR_PIN, LOW);
    analogWrite(LEFT_PWM_PIN, speed);
    analogWrite(RIGHT_PWM_PIN, speed);
}

void turnLeft(int speed) {
    digitalWrite(LEFT_DIR_PIN, LOW);
    digitalWrite(RIGHT_DIR_PIN, HIGH);
    analogWrite(LEFT_PWM_PIN, speed / 2);
    analogWrite(RIGHT_PWM_PIN, speed);
}

void turnRight(int speed) {
    digitalWrite(LEFT_DIR_PIN, HIGH);
    digitalWrite(RIGHT_DIR_PIN, LOW);
    analogWrite(LEFT_PWM_PIN, speed);
    analogWrite(RIGHT_PWM_PIN, speed / 2);
}

void stopMotors() {
    analogWrite(LEFT_PWM_PIN, 0);
    analogWrite(RIGHT_PWM_PIN, 0);
}
