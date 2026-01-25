#pragma once

// L298N Motor pins
#define LEFT_IN1 25
#define LEFT_IN2 26
#define LEFT_ENA 27  // PWM for left motor

#define RIGHT_IN3 32
#define RIGHT_IN4 33
#define RIGHT_ENB 14  // PWM for right motor

// Ultrasonic sensor pins
#define ULTRASONIC_TRIG 13
#define ULTRASONIC_ECHO 12

// Constants
#define MAX_SPEED 255
// #define TURN_SPEED 180
#define SAFE_DISTANCE 50
#define DANGER_DISTANCE 40
#define SCAN_TIME 2.5

// Adjustable Settings from G
const long SCAN_TIME_SEC = 3;       // Seconds to scan (approx 330 degrees)
const long IR_TIMEOUT = 2000;       // Max time to drive forward looking for color
const int SLOW_SPEED = 100;         // Speed for creeping up to object
const int FAST_SPEED = 180;
const int TURN_SPEED = 120;
