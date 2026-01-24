#include "navigation.h"
#include "sensors.h"
#include "motors.h"

void decideMovement() {
  int dist = getDistance();

  if (dist < 20) {
    setMotorSpeed(0, 0);
  } else {
    setMotorSpeed(150, 150);
  }
}
