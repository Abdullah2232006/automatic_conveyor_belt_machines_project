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
 *    2. Hold a WHITE surface at the exact conveyor distance (captures MINs).
 *    3. Leave the EMPTY / BLACK belt under the sensor (captures MAXs).
 *    4. Send Abdullah the output `#define` lines
 * ============================================================================
 */

#include <Arduino.h>

#define TCS_S2_PIN   A0
#define TCS_S3_PIN   A1
#define TCS_OUT_PIN  A2

#define SAMPLES_PER_READ  5
#define PRINT_INTERVAL_MS 500

unsigned long rMin = 99999, rMax = 0;
unsigned long gMin = 99999, gMax = 0;
unsigned long bMin = 99999, bMax = 0;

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

void resetMinMax() {
  rMin = gMin = bMin = 99999;
  rMax = gMax = bMax = 0;
  Serial.println(F("\n[CAL] Min/Max reset!"));
}

void setup() {
  Serial.begin(9600);
  pinMode(TCS_S2_PIN, OUTPUT);
  pinMode(TCS_S3_PIN, OUTPUT);
  pinMode(TCS_OUT_PIN, INPUT);

  Serial.println(F("=== TCS3200 Calibration ==="));
  Serial.println(F("1) Show WHITE surface (records MIN)"));
  Serial.println(F("2) Show EMPTY BELT / BLACK (records MAX)"));
  Serial.println(F("3) Send 'r' to reset min/max\n"));
}

void loop() {
  if (Serial.available() > 0) {
    char cmd = Serial.read();
    if (cmd == 'r' || cmd == 'R') resetMinMax();
  }

  unsigned long r = readChannelAvg(LOW,  LOW);
  unsigned long g = readChannelAvg(HIGH, HIGH);
  unsigned long b = readChannelAvg(LOW,  HIGH);

  if (r == 0 || g == 0 || b == 0) {
    Serial.println(F("[ERROR] No signal (timeout) — check OUT (A2), 5V, GND"));
    delay(500);
    return;
  }

  if (r < rMin) rMin = r;
  if (r > rMax) rMax = r;
  if (g < gMin) gMin = g;
  if (g > gMax) gMax = g;
  if (b < bMin) bMin = b;
  if (b > bMax) bMax = b;

  static unsigned long lastPrintMs = 0;
  if (millis() - lastPrintMs >= PRINT_INTERVAL_MS) {
    lastPrintMs = millis();

    Serial.print(F("RAW -> R: ")); Serial.print(r);
    Serial.print(F(" | G: "));      Serial.print(g);
    Serial.print(F(" | B: "));      Serial.println(b);

    Serial.println(F("--- Copy to 01_Config.h ---"));
    Serial.print(F("#define TCS_R_MIN ")); Serial.println(rMin);
    Serial.print(F("#define TCS_R_MAX ")); Serial.println(rMax);
    Serial.print(F("#define TCS_G_MIN ")); Serial.println(gMin);
    Serial.print(F("#define TCS_G_MAX ")); Serial.println(gMax);
    Serial.print(F("#define TCS_B_MIN ")); Serial.println(bMin);
    Serial.print(F("#define TCS_B_MAX ")); Serial.println(bMax);
    Serial.println();
  }
}
