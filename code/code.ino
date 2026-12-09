/*
 * ============================================================================
 *  نظام السير الناقل الآلي — جزء عبد الرحمن (Abdellrahman)
 *  ColorSorter.ino — الملف الرئيسي: الأزرار + الإيقاف/الاستئناف الإجباري
 * ============================================================================
 *  التقسيمة:
 *    عبد الرحمن (الكود ده): الموتور والدرايفر (Motor.h) + الشاشة
 *    (LCD_Display.h) + الإيقاف والاستئناف الإجباري (هنا) + كل الإعدادات
 *    والبينات والمتغيرات المشتركة في Config.h
 *    عبد الله: حساس اللون و IR والسيرفو والعدّ والبيزر — بيتوصل بنا عبر
 *    عقد الدمج المكتوب في Config.h
 *
 *  التشغيل:
 *    SW1 (D2): إيقاف إجباري فوري في أي حالة — يوقف الموتور ويعرض Force Stopped
 *    SW2 (D3): استئناف — يرجّع التحكم الطبيعي وبيغطي أي اكتشاف خاطئ قبلها
 * ============================================================================
 *  ملاحظة: اسم الملف ده لازم يبقى نفس اسم الفولدر (ColorSorter) عشان
 *  Arduino IDE يفتحه صح.
 * ============================================================================
 */

#include "01_Config.h"
#include "02_LCD_Display.h"
#include "03_Motor.h"
#include "04_TCS.h"
#include "05_Servo.h"

/* ── حالة كل زر لتنعيم الارتجاج ── */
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

/* ── الإيقاف الإجباري والاستئناف — الميزتان 7 و 8 من المواصفات ── */

void forceStop() {
  if (forceStopped) return;         // الضغط المتكرر مش هيغير حاجة
  forceStopped = true;
  motorBrake();                      // الموتور يقف فوراً في أي حالة
  Serial.println(F("[CTRL] FORCE STOP"));
  // للدمج: عبد الله يقرأ forceStopped ويقف هو كمان (سيرفو وتنبيه)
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

  if (!forceStopped) return;
  forceStopped = false;

  if (sysStatus == STATUS_OBSTACLE) {
    setSysStatus(STATUS_RUNNING);
    setColorState(COLOR_NONE);
  }

  Serial.println(F("[CTRL] Force Resume"));
}

void resetCounts() {
  countRed   = 0;
  countGreen = 0;
  countBlue  = 0;
  Serial.println(F("[CTRL] Counters Reset"));
}

/* ── الوضع التجريبي (DEMO_MODE = 1 في Config.h): ──
 * بيزوّد العدّادات تلقائياً بدل كود عبد الله عشان عبد الرحمن يجرب
 * الموتور والشاشة والأزرار لوحده قبل الدمج. بتختفي تلقائياً مع DEMO_MODE = 0 */
#if DEMO_MODE

int demoNextColor = 0;
unsigned long demoLastMs = 0;

void demoUpdate() {
  if (forceStopped) return;
  if (millis() - demoLastMs < 3000) return;   // منتج كل 3 ثواني
  demoLastMs = millis();
  if (demoNextColor == 0)      countGreen++;
  else if (demoNextColor == 1) countBlue++;
  else                         countRed++;
  demoNextColor = (demoNextColor + 1) % 3;
}

#endif /* DEMO_MODE */

/* ── الإعداد ── */

void setup() {
  Serial.begin(9600);

  // lcdSetup();
  // motorStop();                      // السير يبدأ واقف دايماً
  // delay(1200);                      // وقت شاشة الترحيب

#if DEMO_MODE
  demoLastMs = millis();
  // Serial.println(F("=== DEMO MODE: testing Abdellrahman's part standalone ==="));
#else
  Serial.println(F("=== Abdellrahman control module ready ==="));
#endif

  pinMode(BTN_FORCE_STOP, INPUT_PULLUP);
  pinMode(BTN_RESUME,     INPUT_PULLUP);
  pinMode(PIN_BTN_RESET,  INPUT_PULLUP);

  tcsSetup();
  servoSetup();
}

/* ── الحلقة الرئيسية ── */

void loop() {
  /* الأزرار أولاً — شغالة في أي حالة */
  if (buttonPressed(BTN_FORCE_STOP,   btnStopLastLevel,   btnStopLastMs))   forceStop();
  if (buttonPressed(BTN_RESUME, btnResumeLastLevel, btnResumeLastMs)) forceResume();
  if (buttonPressed(PIN_BTN_RESET,    btnResetLastLevel,  btnResetLastMs))  resetCounts();

  motorUpdate();                    /* الموتور: يطبق الطلب + الإيقاف الإجباري */

#if DEMO_MODE
  // demoUpdate();                     /* محاكاة العدّ — تختفي مع DEMO_MODE = 0 */
#endif

  // lcdUpdate();
  servoUpdate();
  tcsDemoUpdate();

  if (sysStatus == STATUS_OBSTACLE && !forceStopped) {
    forceStop();
    for (int i = 0; i < 4; i++) {
      digitalWrite(PIN_ALERT, HIGH);
      delay(500);
      digitalWrite(PIN_ALERT, LOW);
      delay(500);
    }
  }
}
