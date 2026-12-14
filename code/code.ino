/*
 * ============================================================================
 *  Main Code for the Conveyor Belt Control System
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
int btnStopLastLevel   = HIGH;
unsigned long btnStopLastMs   = 0;
int btnResumeLastLevel = HIGH;
unsigned long btnResumeLastMs = 0;
int btnResetLastLevel  = HIGH;
unsigned long btnResetLastMs  = 0;


/* بترجع true مرة واحدة عند الضغط الفعلي (الأزرار مربوطة بين البين و GND) */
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


void forceStop() {
  if (forceStopped) return;         // الضغط المتكرر مش هيغير حاجة
  forceStopped = true;
  motorBrake();
  Serial.println(F("[CTRL] FORCE STOP"));
}


void forceResume() {
  // First press at startup: start the system from Ready -> Running
  if (sysStatus == STATUS_READY) {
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

  if (!forceStopped) return;
  forceStopped = false;

  if (sysStatus == STATUS_OBSTACLE) {
    setSysStatus(STATUS_RUNNING);
    setColorState(COLOR_NONE);
  }

  Serial.println(F("[CTRL] Force Resume"));
}


/*
==============================
Reset color counts
==============================
*/
void resetCounts() {
  countRed   = 0;
  countGreen = 0;
  countBlue  = 0;
  Serial.println(F("[CTRL] Counters Reset"));
}


void setup() {
  Serial.begin(9600);

  lcdSetup();
  motorPinsSetup();
  motorStop();                      // السير يبدأ واقف دايماً
  // delay(1200);                      // وقت شاشة الترحيب

  pinMode(BTN_FORCE_STOP, INPUT_PULLUP);
  pinMode(BTN_RESUME,     INPUT_PULLUP);
  pinMode(PIN_BTN_RESET,  INPUT_PULLUP);
  pinMode(PIN_ALERT,      OUTPUT);
  digitalWrite(PIN_ALERT, LOW);

  tcsSetup();
  servoSetup();
}


void loop() {
  /* الأزرار أولاً — شغالة في أي حالة */
  if (buttonPressed(BTN_FORCE_STOP,   btnStopLastLevel,   btnStopLastMs))   forceStop();
  if (buttonPressed(BTN_RESUME, btnResumeLastLevel, btnResumeLastMs)) forceResume();
  if (buttonPressed(PIN_BTN_RESET,    btnResetLastLevel,  btnResetLastMs))  resetCounts();

  /*
  ======================================================
  Update the system: motor, LCD, servo, and TCS demo
  ======================================================
  */
  motorUpdate();                    /* الموتور: يطبق الطلب + الإيقاف الإجباري */
  lcdUpdate();
  servoUpdate();
#if DEMO_MODE
  tcsSerialTestUpdate();
#else
  tcsUpdate();
#endif


  /*
  =================================================
  Emergency Stop and alert on Obstacle Detection
  =================================================
  */
  if (sysStatus == STATUS_OBSTACLE && !forceStopped) {
    forceStop();
    delay(255);    // Hold dynamic brake for 255ms
    motorStop();   // Release the (1,1) brake before blinking
    for (int i = 0; i < ALERT_BLINK_COUNT; i++) {
      digitalWrite(PIN_ALERT, HIGH);
      delay(ALERT_BLINK_MS);
      digitalWrite(PIN_ALERT, LOW);
      delay(ALERT_BLINK_MS);
    }
  }
}
