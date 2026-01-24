#include "config.h"
#include "motors.h"
#include "sensors.h"
#include "navigation.h"
#include "comms.h"

void setup() {
  initMotors();
  initSensors();
  initComms();
}

void loop() {
  readSensors();
  decideMovement();
  updateMotors();
}
