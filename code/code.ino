/*
 * ============================================================================
 *  Main Code for the Conveyor Belt Control System
 *  Orchestrates buttons, motor driver, I2C LCD, TCS3200 color sensor,
 *  and sorting servos in a non-blocking main loop.
 * ============================================================================
 */

#include "01_Config.h"
#include "02_LCD_Display.h"
#include "03_Motor.h"
#include "04_TCS.h"
#include "05_Servo.h"

/*
==============================
Handle buttons with debounce
==============================
*/
// Track the last stable state and timestamp for each active-LOW pushbutton
int btnStopLastLevel          = HIGH;
unsigned long btnStopLastMs   = 0;
int btnResumeLastLevel        = HIGH;
unsigned long btnResumeLastMs = 0;
int btnResetLastLevel         = HIGH;
unsigned long btnResetLastMs  = 0;

/*
 * Edge-triggered button debouncer (buttons are wired between pin and GND).
 * Returns true once per physical press after the signal stays stable
 * for BTN_DEBOUNCE_MS.
 */
bool buttonPressed(int pin, int &lastLevel, unsigned long &lastMs) {
  int reading = digitalRead(pin);
  if (reading != lastLevel && (millis() - lastMs) > BTN_DEBOUNCE_MS) {
    lastLevel = reading;
    lastMs = millis();
    if (reading == LOW) return true;
  }
  return false;
}

/*
==============================
Force stop and resume functions
==============================
*/

/*
 * Immediately halts the conveyor using dynamic braking (1,1 on L293D)
 * and sets forceStopped so sensors and servos pause until resumed.
 */
void forceStop() {
  if (forceStopped) return;         // Ignore repeated presses while already stopped
  forceStopped = true;
  motorBrake();
  Serial.println(F("[CTRL] FORCE STOP"));
}

/*
 * Handles BTN_RESUME presses based on the current system state:
 *  - STATUS_READY:      Initial startup (moves servos home and starts belt).
 *  - STATUS_SENSOR_ERR: Clears TCS3200 error state and restarts the belt.
 *  - Force-stopped:     Clears forceStopped to resume the belt.
 */
void forceResume() {
  // First press at startup: start the system from Ready -> Running
  if (sysStatus == STATUS_READY) {
    forceStopped = false;
    setSysStatus(STATUS_RUNNING);
    servoStart();
    requestMotorRun();
    Serial.println(F("[CTRL] System Started"));
    return;
  }

  // Recover from TCS sensor error and restart the belt
  if (sysStatus == STATUS_SENSOR_ERR) {
    forceStopped = false;
    setSysStatus(STATUS_RUNNING);
    setColorState(COLOR_NONE);
    requestMotorRun();
    Serial.println(F("[CTRL] Resumed from Sensor Error"));
    return;
  }

  // Nothing to resume if the system is not currently force-stopped
  if (!forceStopped) return;
  forceStopped = false;

  /*
   * Obstacle recovery commented out: STATUS_OBSTACLE is dead code (never set
   * anywhere since 05_Servo.h pauses TCS reads during SERVO_HOLD_MS). Also,
   * clearing detectedColor here without resetting activeServoColor / servoBusy
   * would desync 04_TCS.h and 05_Servo.h if an obstacle occurred mid-sort.
   */
  // if (sysStatus == STATUS_OBSTACLE) {
  //   setSysStatus(STATUS_RUNNING);
  //   setColorState(COLOR_NONE);
  // }

  Serial.println(F("[CTRL] Force Resume"));
}

/*
==============================
Reset color counts
==============================
*/

/* Resets all three sorted-item counters displayed on the 16x2 LCD. */
void resetCounts() {
  countRed   = 0;
  countGreen = 0;
  countBlue  = 0;
  Serial.println(F("[CTRL] Counters Reset"));
}

/*
 * Runs once on power-up/reset: initializes Serial, LCD, motor shield pins
 * (keeping the belt stopped), button/LED GPIO, TCS3200 sensor, and servos.
 */
void setup() {
  Serial.begin(9600);

  // Initialize I2C LCD and show welcome banner
  lcdSetup();

  // Configure L293D/74HC595 pins and ensure the belt starts stopped
  motorPinsSetup();
  motorStop();
  delay(1200);                   // Optional extra pause for welcome screen

  // Configure active-LOW pushbuttons (internal pull-ups) and red alert LED
  pinMode(BTN_FORCE_STOP, INPUT_PULLUP);
  pinMode(BTN_RESUME,     INPUT_PULLUP);
  pinMode(PIN_BTN_RESET,  INPUT_PULLUP);
  pinMode(PIN_ALERT,      OUTPUT);
  digitalWrite(PIN_ALERT, LOW);

  // Initialize color sensor pins and move all servos to their home angle
  tcsSetup();
  servoSetup();
}

/*
 * Main non-blocking control loop:
 *  1. Poll user buttons first so Force Stop is always immediate.
 *  2. Update motor PWM/braking, LCD display, servo timers, and color sensor.
 */
void loop() {
  // 1) Poll pushbuttons first — responsive in every system state
  if (buttonPressed(BTN_FORCE_STOP, btnStopLastLevel,   btnStopLastMs))   forceStop();
  if (buttonPressed(BTN_RESUME,     btnResumeLastLevel, btnResumeLastMs)) forceResume();
  if (buttonPressed(PIN_BTN_RESET,  btnResetLastLevel,  btnResetLastMs))  resetCounts();

  // 2) Update all subsystems (motor soft-start/brake, LCD refresh, servo hold, TCS3200)
  motorUpdate();
  lcdUpdate();
  servoUpdate();
#if DEMO_MODE
  tcsSerialTestUpdate();            // Simulated color input via Serial ('r', 'g', 'b')
#else
  tcsUpdate();                      // Live TCS3200 color sensor reading
#endif

  /*
   * 3) Obstacle emergency stop & visual alert — COMMENTED OUT:
   *  - Dead code: setSysStatus(STATUS_OBSTACLE) is never called anywhere (05_Servo.h
   *    pauses TCS reads during SERVO_HOLD_MS instead of flagging an obstacle).
   *  - Calling forceStop() sets forceStopped = true, causing lcdUpdate() to show
   *    "Force Stopped" instead of "Obstacle!".
   *  - Uses blocking delay() calls (~2.255s total), freezing buttons and LCD, and
   *    duplicates motorUpdate()'s non-blocking BRAKE_HOLD_MS auto-release.
   */
  // if (sysStatus == STATUS_OBSTACLE && !forceStopped) {
  //   // The next 3 lines simulates the normal braking behavior of the belt when an obstacle is detected
  //   forceStop();                    // Engage (1,1) dynamic brake
  //   delay(255);                     // Hold dynamic brake for 255ms
  //   motorStop();                    // Release the (1,1) brake before blinking
  //
  //   for (int i = 0; i < ALERT_BLINK_COUNT; i++) {
  //     digitalWrite(PIN_ALERT, HIGH);
  //     delay(ALERT_BLINK_MS);
  //     digitalWrite(PIN_ALERT, LOW);
  //     delay(ALERT_BLINK_MS);
  //   }
  // }
}
