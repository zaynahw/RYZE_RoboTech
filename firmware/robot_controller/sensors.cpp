#include <Arduino.h>
#include "config.h"
#include "sensors.h"

static int distance = 0;

void initSensors() {
  // pinMode(DIST_SENSOR_PIN, INPUT);
}

void readSensors() {
  // distance = analogRead(DIST_SENSOR_PIN);
}

int getDistance() {
  return distance;
}
