#pragma once

// L298N Motor pins
#define LEFT_IN1 32
#define LEFT_IN2 33
#define LEFT_ENA 35  // PWM for left motor

#define RIGHT_IN3 25
#define RIGHT_IN4 26
#define RIGHT_ENB 27  // PWM for right motor

// Ultrasonic sensor pins
#define ULTRASONIC_TRIG 10
#define ULTRASONIC_ECHO 11

// Constants
#define MAX_SPEED 255
#define TURN_SPEED 180
#define SAFE_DISTANCE 30
#define DANGER_DISTANCE 15
