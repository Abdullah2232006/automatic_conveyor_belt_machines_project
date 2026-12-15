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
  servoRed.write(SERVO_HOME_ANGLE);
  delay(100); // to prevent current spike when attaching multiple servos

  servoGreen.attach(SERVOGREEN_PIN);
  servoGreen.write(SERVO_HOME_ANGLE);
  delay(100); // to prevent current spike when attaching multiple servos

  servoBlue.attach(SERVOBLUE_PIN);
  servoBlue.write(SERVO_HOME_ANGLE);
  delay(100); // to prevent current spike when attaching multiple servos

  Serial.println(F("[SERVO] Setup complete (all servos at HOME)"));
}


/*
* Moves servos to home angle
*/
void servoStart() {
  // Set servos to the start position (home angle) when the system starts or resumes from a force stop.
  servoRed.write(SERVO_HOME_ANGLE);
  servoGreen.write(SERVO_HOME_ANGLE);
  servoBlue.write(SERVO_HOME_ANGLE);
  servoBusy = false;
  digitalWrite(PIN_ALERT, LOW);

  Serial.println(F("[SERVO] System Started"));
}


/*
 * Updates the servo state based on detectedColor and system status:
 *  - While Force Stop is active, resets startTime so an open servo gets a full
 *    SERVO_HOLD_MS window after Resume instead of closing immediately.
 *  - Keeps detectedColor non-NONE while a servo is open so 04_TCS.h pauses reads
 *    until the servo finishes SERVO_HOLD_MS and returns to SERVO_HOME_ANGLE.
 */
void servoUpdate() {
  // While Force Stop is active, keep resetting startTime so an open servo
  // gets a fresh SERVO_HOLD_MS hold window once resumed
  if (forceStopped) {
    if (activeServoColor != COLOR_NONE) {
      startTime = millis();
    }
    return;
  }

  if (sysStatus != STATUS_RUNNING) return;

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
      servoBusy = false;
      digitalWrite(PIN_ALERT, LOW);     // LED OFF: safe to add next product
      setColorState(COLOR_NONE);  // Ready for next color now that servo returned home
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
    servoBusy = true;
    digitalWrite(PIN_ALERT, HIGH);  // LED ON: sorting in progress, do not add another product
  }
}