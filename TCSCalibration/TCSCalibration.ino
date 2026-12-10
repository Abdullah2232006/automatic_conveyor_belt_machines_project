/*
 * ============================================================================
 *  TCSCalibration.ino — Standalone TCS3200 Calibration Sketch
 * ============================================================================
 *  Wiring (matches 01_Config.h):
 *    - S0  -> 5V,  S1 -> GND  (20% frequency scaling)
 *    - S2  -> A0
 *    - S3  -> A1
 *    - OUT -> A2
 *    - VCC -> 5V,  GND -> GND
 *
 *  How to calibrate:
 *    1. Upload this sketch and open Serial Monitor at 9600 baud.
 *    2. Follow the timed prompts for WHITE (captures MINs) and BLACK (captures MAXs).
 *    3. Send Abdullah the output `#define` lines (or send 'r' to recalibrate).
 * ============================================================================
 */

#include <Arduino.h>

#define TCS_S2_PIN   A0
#define TCS_S3_PIN   A1
#define TCS_OUT_PIN  A2

#define SAMPLES_PER_READ  5
#define PROMPT_WAIT_MS    2000
#define BETWEEN_WAIT_MS   5000

unsigned long rMin = 0, rMax = 0;
unsigned long gMin = 0, gMax = 0;
unsigned long bMin = 0, bMax = 0;

unsigned long readChannelAvg(bool s2, bool s3) {
  digitalWrite(TCS_S2_PIN, s2);
  digitalWrite(TCS_S3_PIN, s3);
  delayMicroseconds(100);

  unsigned long sum = 0;
  uint8_t valid = 0;
  for (uint8_t i = 0; i < SAMPLES_PER_READ; i++) {
    unsigned long pw = pulseIn(TCS_OUT_PIN, LOW, 25000);
    if (pw > 0) {
      sum += pw;
      valid++;
    }
  }
  return (valid > 0) ? (sum / valid) : 0;
}

bool readRGB(unsigned long &r, unsigned long &g, unsigned long &b) {
  r = readChannelAvg(LOW,  LOW);
  g = readChannelAvg(HIGH, HIGH);
  b = readChannelAvg(LOW,  HIGH);

  if (r == 0 || g == 0 || b == 0) {
    Serial.println(F("[ERROR] No signal (timeout) — check OUT (A2), 5V, GND"));
    return false;
  }
  return true;
}

void runCalibration() {
  Serial.println(F("\n=== TCS3200 Calibration ==="));

  Serial.println(F("Bring a WHITE surface"));
  delay(PROMPT_WAIT_MS);

  if (!readRGB(rMin, gMin, bMin)) {
    Serial.println(F("Calibration aborted. Send 'r' to retry.\n"));
    return;
  }
  Serial.print(F("WHITE (MIN) -> R: ")); Serial.print(rMin);
  Serial.print(F(" | G: "));             Serial.print(gMin);
  Serial.print(F(" | B: "));             Serial.println(bMin);

  delay(BETWEEN_WAIT_MS);

  Serial.println(F("Bring a BLACK surface"));
  delay(PROMPT_WAIT_MS);

  if (!readRGB(rMax, gMax, bMax)) {
    Serial.println(F("Calibration aborted. Send 'r' to retry.\n"));
    return;
  }
  Serial.print(F("BLACK (MAX) -> R: ")); Serial.print(rMax);
  Serial.print(F(" | G: "));             Serial.print(gMax);
  Serial.print(F(" | B: "));             Serial.println(bMax);

  Serial.println(F("\n--- Copy to 01_Config.h ---"));
  Serial.print(F("#define TCS_R_MIN ")); Serial.println(rMin);
  Serial.print(F("#define TCS_R_MAX ")); Serial.println(rMax);
  Serial.print(F("#define TCS_G_MIN ")); Serial.println(gMin);
  Serial.print(F("#define TCS_G_MAX ")); Serial.println(gMax);
  Serial.print(F("#define TCS_B_MIN ")); Serial.println(bMin);
  Serial.print(F("#define TCS_B_MAX ")); Serial.println(bMax);
  Serial.println(F("\nDone! Send 'r' to recalibrate."));
}

void setup() {
  Serial.begin(9600);
  pinMode(TCS_S2_PIN, OUTPUT);
  pinMode(TCS_S3_PIN, OUTPUT);
  pinMode(TCS_OUT_PIN, INPUT);

  runCalibration();
}

void loop() {
  if (Serial.available() > 0) {
    char cmd = Serial.read();
    if (cmd == 'r' || cmd == 'R') {
      runCalibration();
    }
  }
}
