/*
 * ============================================================================
 *  04_TCS.h — Demo TCS3200 Color Sensor Module
 * ============================================================================
 *  Simulates color detection every 3 seconds so 05_Servo.h can be tested
 *  without the physical TCS3200 sensor connected.
 *
 *  Contract with 05_Servo.h:
 *    - Sets `detectedColor` (COLOR_RED / COLOR_GREEN / COLOR_BLUE) once per
 *      simulated product, and increments countRed / countGreen / countBlue.
 *    - 05_Servo.h should consume `detectedColor` and reset it to COLOR_NONE.
 * ============================================================================
 */

#pragma once
#include <Arduino.h>
#include "01_Config.h"

#define TCS_DEMO_INTERVAL_MS 2000

/* Initialize TCS3200 pins (kept ready for real sensor integration) */
void tcsSetup() {
  pinMode(TCS_S2_PIN, OUTPUT);
  pinMode(TCS_S3_PIN, OUTPUT);
  pinMode(TCS_OUT_PIN, INPUT);
}

/* Non-blocking demo update: cycles Red -> Green -> Blue every 3 seconds */
void tcsUpdate() {
  if (forceStopped) return;                   // Do nothing during Force Stop
  if (detectedColor != COLOR_NONE) return;    // Wait until Servo consumes previous color

  static unsigned long lastMs = 0;
  static uint8_t nextColorIdx = 0;

  if (millis() - lastMs < TCS_DEMO_INTERVAL_MS) return;
  lastMs = millis();

  if (nextColorIdx == 0) {
    detectedColor = COLOR_RED;
    countRed++;
    Serial.println(F("[TCS DEMO] Detected: RED"));
  } else if (nextColorIdx == 1) {
    detectedColor = COLOR_GREEN;
    countGreen++;
    Serial.println(F("[TCS DEMO] Detected: GREEN"));
  } else {
    detectedColor = COLOR_BLUE;
    countBlue++;
    Serial.println(F("[TCS DEMO] Detected: BLUE"));
  }

  // value of nextColorIdx will repeat in a cycle: 0 → 1 → 2 → 0 forever. 
  nextColorIdx = (nextColorIdx + 1) % 3;
}
