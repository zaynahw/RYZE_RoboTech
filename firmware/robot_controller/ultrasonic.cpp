#include "ultrasonic.h"
#include "config.h"

void initUltrasonic() {
    pinMode(ULTRASONIC_TRIG, OUTPUT);
    pinMode(ULTRASONIC_ECHO, INPUT);
}

float readUltrasonic() {
    digitalWrite(ULTRASONIC_TRIG, LOW);
    delayMicroseconds(2);
    digitalWrite(ULTRASONIC_TRIG, HIGH);
    delayMicroseconds(10);
    digitalWrite(ULTRASONIC_TRIG, LOW);

    // long duration = pulseIn(ULTRASONIC_ECHO, HIGH, 30000);
    // if (duration == 0) return -1; // no reading

    // return duration / 58.0; // distance in cm
    float duration = pulseIn(ULTRASONIC_ECHO, HIGH);
    return duration * 0.034 / 2;
}
