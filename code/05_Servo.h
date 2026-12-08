#pragma once
#include <Arduino.h>
#include <Servo.h>
#include "01_Config.h"

#define SERVO_HOME_ANGLE    0
#define SERVO_ACTIVE_ANGLE  45
#define SERVO_HOLD_MS       600

Servo servoRed;
Servo servoGreen;
Servo servoBlue;

void servoSetup() {
  servoRed.attach(SERVORED_PIN);
  servoGreen.attach(SERVOGREEN_PIN);
  servoBlue.attach(SERVOBLUE_PIN);

  servoRed.write(SERVO_HOME_ANGLE);
  servoGreen.write(SERVO_HOME_ANGLE);
  servoBlue.write(SERVO_HOME_ANGLE);
}