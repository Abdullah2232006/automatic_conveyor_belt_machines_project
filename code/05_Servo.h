#pragma once
#include <Arduino.h>
#include <Servo.h>
#include "01_Config.h"

Servo servoRed;
Servo servoGreen;
Servo servoBlue;

static ProductColor activeServoColor = COLOR_NONE;
static unsigned long startTime = 0;


/*
* Initialize the servo pins and set them to the home position.
*/
void servoSetup() {
  servoRed.attach(SERVORED_PIN);
  servoGreen.attach(SERVOGREEN_PIN);
  servoBlue.attach(SERVOBLUE_PIN);

  servoRed.write(SERVO_HOME_ANGLE);
  servoGreen.write(SERVO_HOME_ANGLE);
  servoBlue.write(SERVO_HOME_ANGLE);
  Serial.println(F("[SERVO] Setup complete (all servos at HOME)"));
}


/*
* Moves servos to home angle
*/
void servoStart() {
  servoRed.write(SERVO_HOME_ANGLE);
  servoGreen.write(SERVO_HOME_ANGLE);
  servoBlue.write(SERVO_HOME_ANGLE);

  Serial.println(F("[SERVO] System Started"));
}


/*
* Updates the servo state based on the detected color, system status and color count.
* If a color is detected, the corresponding servo is activated and the product count is updated.
* Has a protection for multiple products read by the sensor -> change system state to STATUS_OBSTACLE and stop the motor.
*/
void servoUpdate() {
  if (forceStopped || sysStatus == STATUS_READY) return;

  if (activeServoColor != COLOR_NONE) {
    
    if (millis() - startTime >= SERVO_HOLD_MS) {
      if (activeServoColor == COLOR_RED) {
        servoRed.write(SERVO_HOME_ANGLE);
        Serial.println(F("[SERVO] RED -> HOME"));
      } else if (activeServoColor == COLOR_GREEN) {
        servoGreen.write(SERVO_HOME_ANGLE);
        Serial.println(F("[SERVO] GREEN -> HOME"));
      } else if (activeServoColor == COLOR_BLUE) {
        servoBlue.write(SERVO_HOME_ANGLE);
        Serial.println(F("[SERVO] BLUE -> HOME"));
      }
      activeServoColor = COLOR_NONE;
      return;
    }

    if (detectedColor != COLOR_NONE) {
      Serial.println(F("[SERVO] OBSTACLE! New color while servo active"));
      setSysStatus(STATUS_OBSTACLE);
      return;
    }

    return; // prevent starting a new servo while there is an active one
  }

  if (detectedColor == COLOR_RED) {
    servoRed.write(SERVO_ACTIVE_ANGLE);
    countRed++;
    activeServoColor = COLOR_RED;
    Serial.print(F("[SERVO] RED -> ACTIVE (countRed = "));
    Serial.print(countRed);
    Serial.println(')');
  } else if (detectedColor == COLOR_GREEN) {
    servoGreen.write(SERVO_ACTIVE_ANGLE);
    countGreen++;
    activeServoColor = COLOR_GREEN;
    Serial.print(F("[SERVO] GREEN -> ACTIVE (countGreen = "));
    Serial.print(countGreen);
    Serial.println(')');
  } else if (detectedColor == COLOR_BLUE) {
    servoBlue.write(SERVO_ACTIVE_ANGLE);
    countBlue++;
    activeServoColor = COLOR_BLUE;
    Serial.print(F("[SERVO] BLUE -> ACTIVE (countBlue = "));
    Serial.print(countBlue);
    Serial.println(')');
  }

  if (activeServoColor != COLOR_NONE) {
    startTime = millis();
    setColorState(COLOR_NONE);  // Reset detectedColor so it only triggers once
  }
}