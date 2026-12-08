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
  motorStop();                      // الموتور يقف فوراً في أي حالة
  Serial.println(F("[CTRL] FORCE STOP"));
  // للدمج: عبد الله يقرأ forceStopped ويقف هو كمان (سيرفو وتنبيه)
}

void forceResume() {
  if (!forceStopped) return;        // الاستئناف من غير إيقاف مش هيغير حاجة
  forceStopped = false;
  Serial.println(F("[CTRL] Force Resume"));
  // الموتور بيرجع يطبق الطلب الحالي (motorRequested) تلقائياً جوه motorUpdate()
}

/* ── الوضع التجريبي (DEMO_MODE = 1 في Config.h): ──
 * بيزوّد العدّادات تلقائياً بدل كود عبد الله عشان عبد الرحمن يجرب
 * الموتور والشاشة والأزرار لوحده قبل الدمج. بتختفي تلقائياً مع DEMO_MODE = 0 */
#if DEMO_MODE

int demoNextColor = 0;             // تناوب: أخضر ثم أزرق ثم أحمر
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

  // pinMode(PIN_MOTOR_ENA, OUTPUT);
  // pinMode(PIN_MOTOR_IN1, OUTPUT);
  // pinMode(PIN_MOTOR_IN2, OUTPUT);
  // pinMode(PIN_BTN_STOP,   INPUT_PULLUP);
  // pinMode(PIN_BTN_RESUME, INPUT_PULLUP);

  lcdSetup();
  // motorStop();                      // السير يبدأ واقف دايماً
  // delay(1200);                      // وقت شاشة الترحيب

#if DEMO_MODE
  // requestMotorRun();                // في التجربة: الموتور يشتغل على طول
  demoLastMs = millis();
  Serial.println(F("=== DEMO MODE: testing Abdellrahman's part standalone ==="));
#else
  Serial.println(F("=== Abdellrahman control module ready ==="));
#endif

  servoSetup();
}

/* ── الحلقة الرئيسية ── */

void loop() {
  /* الأزرار أولاً — شغالة في أي حالة */
  // if (buttonPressed(PIN_BTN_STOP,   btnStopLastLevel,   btnStopLastMs))   forceStop();
  // if (buttonPressed(PIN_BTN_RESUME, btnResumeLastLevel, btnResumeLastMs)) forceResume();

  // motorUpdate();                    /* الموتور: يطبق الطلب + الإيقاف الإجباري */

#if DEMO_MODE
  // demoUpdate();                     /* محاكاة العدّ — تختفي مع DEMO_MODE = 0 */
#endif

  lcdUpdate();                      /* الشاشة */
}
