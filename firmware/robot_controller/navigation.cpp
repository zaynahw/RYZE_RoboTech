#include <Arduino.h>

#include "navigation.h"
#include "motors.h"
#include "config.h"

void autonomousNavigate(float distance) {
    if (distance < 0) {
        stopMotors();
        return;
    }

    if (distance > SAFE_DISTANCE) {
        moveForward(MAX_SPEED);
    }
    else if (distance > DANGER_DISTANCE) {
        turnLeft(TURN_SPEED);
    }
    else {
        stopMotors();
        delay(200);
        turnRight(TURN_SPEED);
        delay(400);
    }
}
