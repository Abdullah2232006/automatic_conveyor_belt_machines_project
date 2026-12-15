/*
 * ============================================================================
 *  04_TCS.h — Demo TCS3200 Color Sensor Module
 * ============================================================================
 *  Simulates color detection every 3 seconds so 05_Servo.h can be tested
 *  without the physical TCS3200 sensor connected.
 *
 *  Contract with 05_Servo.h:
 *    - Sets `detectedColor` (COLOR_RED / COLOR_GREEN / COLOR_BLUE) once per
 *      simulated product.
 *    - 05_Servo.h should consume `detectedColor`, reset it to COLOR_NONE
 *      and update the product count.
 * ============================================================================
 */

#pragma once
#include <Arduino.h>
#include "01_Config.h"


/* Initialize TCS3200 pins  */
void tcsSetup() {
  pinMode(TCS_S2_PIN, OUTPUT);
  pinMode(TCS_S3_PIN, OUTPUT);
  pinMode(TCS_OUT_PIN, INPUT);
}


/* Read the TCS3200 sensor output in pulse width (averaged over TCS_SAMPLES) */
unsigned long tcsRead(bool s2, bool s3) {
  digitalWrite(TCS_S2_PIN, s2);
  digitalWrite(TCS_S3_PIN, s3);

  delayMicroseconds(100);  // Wait for output to stabilize
  unsigned long sum = 0;
  for (uint8_t i = 0; i < TCS_SAMPLES; i++) {
    unsigned long pulseWidth = pulseIn(TCS_OUT_PIN, LOW, 25000);  // Measure LOW pulse width
    if (pulseWidth == 0) return 0;  // Fast exit on sensor timeout
    sum += pulseWidth;
  }
  return sum / TCS_SAMPLES;  // Return averaged pulse width in microseconds
}


/* 
* Read the TCS3200 sensor
* Detect errors in the sensor
* Update the detected color state
*/
void tcsUpdate() {
  static uint8_t failCount = 0;

  if (forceStopped || sysStatus != STATUS_RUNNING) return;
  if (detectedColor != COLOR_NONE) return;  // Wait until Servo consumes previous color

  // read red, green, blue
  unsigned long redPulseWidthRaw = tcsRead(false, false);
  unsigned long greenPulseWidthRaw = tcsRead(true, true);
  unsigned long bluePulseWidthRaw = tcsRead(false, true);

  // add sensor error detection
  if (redPulseWidthRaw == 0 || greenPulseWidthRaw == 0 || bluePulseWidthRaw == 0) {
    failCount++;
    if (failCount >= 5) {
      Serial.println(F("[TCS ERROR] Sensor read failed multiple times."));
      setSysStatus(STATUS_SENSOR_ERR);
      requestMotorStop();
      failCount = 0;
    }
    return;  // Skip this reading
  }
  failCount = 0;

  // calibrate values to 0..255 range
  int redPulseWidthCalibrated = constrain(map(redPulseWidthRaw, TCS_R_MIN, TCS_R_MAX, 255, 0), 0, 255);
  int greenPulseWidthCalibrated = constrain(map(greenPulseWidthRaw, TCS_G_MIN, TCS_G_MAX, 255, 0), 0, 255);
  int bluePulseWidthCalibrated = constrain(map(bluePulseWidthRaw, TCS_B_MIN, TCS_B_MAX, 255, 0), 0, 255);

  //Ignore Empty belt
  if (redPulseWidthCalibrated < TCS_DETECT_THRESHOLD &&
      greenPulseWidthCalibrated < TCS_DETECT_THRESHOLD &&
      bluePulseWidthCalibrated < TCS_DETECT_THRESHOLD) {
    return;  // No product detected
  }

  // Determine the detected color based on calibrated values (0..255)
  // The color with the highest calibrated value is considered the detected color
  // Change color state
  if (redPulseWidthCalibrated > greenPulseWidthCalibrated && redPulseWidthCalibrated > bluePulseWidthCalibrated) {
    setColorState(COLOR_RED);
    Serial.println(F("[TCS] Detected: RED"));
  } else if (greenPulseWidthCalibrated > redPulseWidthCalibrated && greenPulseWidthCalibrated > bluePulseWidthCalibrated) {
    setColorState(COLOR_GREEN);
    Serial.println(F("[TCS] Detected: GREEN"));
  } else if (bluePulseWidthCalibrated > redPulseWidthCalibrated && bluePulseWidthCalibrated > greenPulseWidthCalibrated) {
    setColorState(COLOR_BLUE);
    Serial.println(F("[TCS] Detected: BLUE"));
  } else {
    Serial.println(F("[TCS] Detected: UNKNOWN COLOR"));
  }
}

/*
 * ============================================================================
 * Alternative tcsUpdate() — White/Grey & Edge False-Detection Filter
 * ============================================================================
 * Uncomment this function (and comment out the tcsUpdate() above) to:
 *  - Reject white/grey/ambiguous objects using TCS_COLOR_MARGIN (01_Config.h)
 *  - Require TCS_CONFIRM_READS consecutive matching reads before sorting
 *  - Enforce TCS_COOLDOWN_MS after 05_Servo.h clears detectedColor -> COLOR_NONE
 *  - Short-circuit tcsRead() immediately on timeout
 * ============================================================================
 *
void tcsUpdate() {
  static uint8_t      failCount        = 0;
  static ProductColor candidateColor   = COLOR_NONE;
  static uint8_t      confirmCount     = 0;
  static bool         wasSorting       = false;
  static unsigned long cooldownStartMs = 0;
  static bool         cooldownActive   = false;

  if (forceStopped || sysStatus != STATUS_RUNNING) {
    candidateColor = COLOR_NONE;
    confirmCount   = 0;
    return;
  }

  if (detectedColor != COLOR_NONE) {
    wasSorting = true;                      // Wait until Servo consumes previous color
    return;
  }

  // Start post-sort cooldown the moment 05_Servo.h clears detectedColor -> COLOR_NONE
  if (wasSorting) {
    wasSorting      = false;
    cooldownActive  = true;
    cooldownStartMs = millis();
    candidateColor  = COLOR_NONE;
    confirmCount    = 0;
  }

  if (cooldownActive) {
    if (millis() - cooldownStartMs < TCS_COOLDOWN_MS) return;
    cooldownActive = false;
  }

  // Read red, green, blue (short-circuit immediately on timeout)
  unsigned long redPulseWidthRaw = tcsRead(false, false);
  unsigned long greenPulseWidthRaw = (redPulseWidthRaw > 0) ? tcsRead(true, true) : 0;
  unsigned long bluePulseWidthRaw  = (greenPulseWidthRaw > 0) ? tcsRead(false, true) : 0;

  // Sensor error detection
  if (redPulseWidthRaw == 0 || greenPulseWidthRaw == 0 || bluePulseWidthRaw == 0) {
    candidateColor = COLOR_NONE;
    confirmCount   = 0;
    failCount++;
    if (failCount >= 5) {
      Serial.println(F("[TCS ERROR] Sensor read failed multiple times."));
      setSysStatus(STATUS_SENSOR_ERR);
      requestMotorStop();
      failCount = 0;
    }
    return;  // Skip this reading
  }
  failCount = 0;

  // Calibrate values to 0..255 range
  int r = constrain(map(redPulseWidthRaw,   TCS_R_MIN, TCS_R_MAX, 255, 0), 0, 255);
  int g = constrain(map(greenPulseWidthRaw, TCS_G_MIN, TCS_G_MAX, 255, 0), 0, 255);
  int b = constrain(map(bluePulseWidthRaw,  TCS_B_MIN, TCS_B_MAX, 255, 0), 0, 255);

  // Ignore empty belt
  if (r < TCS_DETECT_THRESHOLD && g < TCS_DETECT_THRESHOLD && b < TCS_DETECT_THRESHOLD) {
    candidateColor = COLOR_NONE;
    confirmCount   = 0;
    return;
  }

  // Classify only if dominant channel beats the second-highest by >= TCS_COLOR_MARGIN
  ProductColor readColor = COLOR_NONE;
  if (r - g >= TCS_COLOR_MARGIN && r - b >= TCS_COLOR_MARGIN) {
    readColor = COLOR_RED;
  } else if (g - r >= TCS_COLOR_MARGIN && g - b >= TCS_COLOR_MARGIN) {
    readColor = COLOR_GREEN;
  } else if (b - r >= TCS_COLOR_MARGIN && b - g >= TCS_COLOR_MARGIN) {
    readColor = COLOR_BLUE;
  } else {
    // Ambiguous / white / grey object: ignore and let pass off the end of the belt
    candidateColor = COLOR_NONE;
    confirmCount   = 0;
    return;
  }

  // Require TCS_CONFIRM_READS consecutive matching reads before triggering a sort
  if (readColor == candidateColor) {
    confirmCount++;
  } else {
    candidateColor = readColor;
    confirmCount   = 1;
  }

  if (confirmCount < TCS_CONFIRM_READS) return;

  confirmCount   = 0;
  candidateColor = COLOR_NONE;
  setColorState(readColor);
  if (readColor == COLOR_RED)        Serial.println(F("[TCS] Detected: RED"));
  else if (readColor == COLOR_GREEN) Serial.println(F("[TCS] Detected: GREEN"));
  else                               Serial.println(F("[TCS] Detected: BLUE"));
}
*/


/* 
* DEMO ONLY
* Non-blocking demo update: cycles Red -> Green -> Blue every 3 seconds
*/

void tcsDemoUpdate() {
  if (forceStopped || sysStatus != STATUS_RUNNING) return;                   // Do nothing during Force Stop
  if (detectedColor != COLOR_NONE) return;    // Wait until Servo consumes previous color

  static unsigned long lastMs = 0;
  static uint8_t nextColorIdx = 0;

  if (millis() - lastMs < TCS_DEMO_INTERVAL_MS) return;
  lastMs = millis();

  if (nextColorIdx == 0) {
    setColorState(COLOR_RED);
    Serial.println(F("[TCS DEMO] Detected: RED"));
  } else if (nextColorIdx == 1) {
    setColorState(COLOR_GREEN);
    Serial.println(F("[TCS DEMO] Detected: GREEN"));
  } else {
    setColorState(COLOR_BLUE);
    Serial.println(F("[TCS DEMO] Detected: BLUE"));
  }

  // value of nextColorIdx will repeat in a cycle: 0 → 1 → 2 → 0 forever. 
  nextColorIdx = (nextColorIdx + 1) % 3;
}


/*
 * DEMO ONLY
 * Interactive Serial color injection for hardware-free simulation (DEMO_MODE = 1).
 * Type 'r', 'g', or 'b' in Serial Monitor; shares TCS_COOLDOWN_MS with tcsUpdate().
 */
void tcsSerialTestUpdate() {
  static unsigned long lastDetectMs = 0;
  static bool cooldownActive = false;

  if (forceStopped || sysStatus != STATUS_RUNNING) return;
  if (detectedColor != COLOR_NONE) return;

  if (cooldownActive) {
    if (millis() - lastDetectMs < TCS_COOLDOWN_MS) {
      while (Serial.available()) Serial.read();
      return;
    }
    cooldownActive = false;
  }

  if (!Serial.available()) return;
  char c = tolower(Serial.read());
  if (c == 'r') {
    setColorState(COLOR_RED);
    Serial.println(F("[SIM] Injected: RED"));
  } else if (c == 'g') {
    lastDetectMs = millis();
    cooldownActive = true;
    setColorState(COLOR_GREEN);
    Serial.println(F("[SIM] Injected: GREEN"));
  } else if (c == 'b') {
    lastDetectMs = millis();
    cooldownActive = true;
    setColorState(COLOR_BLUE);
    Serial.println(F("[SIM] Injected: BLUE"));
  }
}
