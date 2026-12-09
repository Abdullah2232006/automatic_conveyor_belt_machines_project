#pragma once
#include <Arduino.h>
#include <Servo.h>
#include "01_Config.h"

Servo servoRed;
Servo servoGreen;
Servo servoBlue;

static ProductColor activeServoColor = COLOR_NONE;
static unsigned long startTime = 0;

void servoSetup() {
  servoRed.attach(SERVORED_PIN);
  servoGreen.attach(SERVOGREEN_PIN);
  servoBlue.attach(SERVOBLUE_PIN);

  servoRed.write(SERVO_HOME_ANGLE);
  servoGreen.write(SERVO_HOME_ANGLE);
  servoBlue.write(SERVO_HOME_ANGLE);
}

void servoStart() {
  servoRed.write(SERVO_HOME_ANGLE);
  servoGreen.write(SERVO_HOME_ANGLE);
  servoBlue.write(SERVO_HOME_ANGLE);
}

void servoUpdate() {
  if (forceStopped || sysStatus == STATUS_READY) return;

  if (activeServoColor != COLOR_NONE) {
    
    if (millis() - startTime >= SERVO_HOLD_MS) {
      if (activeServoColor == COLOR_RED) {
        servoRed.write(SERVO_HOME_ANGLE);
      } else if (activeServoColor == COLOR_GREEN) {
        servoGreen.write(SERVO_HOME_ANGLE);
      } else if (activeServoColor == COLOR_BLUE) {
        servoBlue.write(SERVO_HOME_ANGLE);
      }
      activeServoColor = COLOR_NONE;
      return;
    }

    if (detectedColor != COLOR_NONE) {
      setSysStatus(STATUS_OBSTACLE);
      return;
    }

    return; // prevent starting a new servo while there is an active one
  }

  if (detectedColor == COLOR_RED) {
    servoRed.write(SERVO_ACTIVE_ANGLE);
    countRed++;
    activeServoColor = COLOR_RED;
  } else if (detectedColor == COLOR_GREEN) {
    servoGreen.write(SERVO_ACTIVE_ANGLE);
    countGreen++;
    activeServoColor = COLOR_GREEN;
  } else if (detectedColor == COLOR_BLUE) {
    servoBlue.write(SERVO_ACTIVE_ANGLE);
    countBlue++;
    activeServoColor = COLOR_BLUE;
  }

  if (activeServoColor != COLOR_NONE) {
    startTime = millis();
    setColorState(COLOR_NONE);  // Reset detectedColor so it only triggers once
  }
}