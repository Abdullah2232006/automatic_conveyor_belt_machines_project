/*
 * ============================================================================
 *  03_Motor.h — موتورا السير (M1 + M2) على شيلد L293D + 74HC595
 *  (جزء عبد الرحمن) — والفرملة جوه نفس الملف
 * ============================================================================
 *  - السير بيتحرك بموتورين DC على ترمينالتي M1 و M2 في الشيلد، والاتنين
 *    بيشتغلوا مع بعض بنفس السرعة والاتجاه — كده السير ماشي مستقيم
 *  - اتجاهات الموتورات بتتحكم فيها أصفار وواحدات بنبعتهن لشريحة الـ 74HC595
 *    المركبة على الشيلد، عبر البينات دي من 01_Config.h:
 *      PIN_SHIELD_DATA (D8) الداتا، PIN_SHIELD_CLK (D4) الكلاك،
 *      PIN_SHIELD_LATCH (D12) الـ latch، PIN_SHIELD_EN (D7) تفعيل خرج
 *      الـ 595 (active LOW — لازم يفضل LOW عشان الخروجات تشتغل)
 *  - السرعة PWM على PIN_SHIELD_M1_PWM (D11) و PIN_SHIELD_M2_PWM (D3)
 *  - خريطة بتات الـ 595 دي نفس الخريطة الرسمية بتاعة مكتبة Adafruit
 *    (AFMotor) للشيلد ده بالظبط:
 *      Q0=M4A  Q1=M2A  Q2=M1A  Q3=M1B  Q4=M2B  Q5=M3A  Q6=M4B  Q7=M3B
 *    احنا بنستخدم M1 و M2 بس — M3 و M4 فاضيين
 *  - مفيش أي مكتبة خارجية هنا — الكود بيشتغل في Arduino IDE وعلى PlatformIO
 *    على طول، ومن غير ما تنزل مكتبة الموتور
 *
 *  ── الفرملة (motorBrake) جوه نفس الملف زي ما اتفقنا ──
 *  بتدخل الاتجاهين HIGH مع PWM كامل — أطراف الموتور بتتقفل على بعض جوه
 *  الـ L293D فالسير بيقف في اللحظة (Dynamic Brake) ويفضل واقف مايزحلقش.
 *  دي مش نفس الإيقاف العادي: motorStop() بتحرر الموتور وبيزحلق شوية.
 *
 *  ملاحظة للتشغيل: سطور الموتور في code.ino متعلقة بالتعليق دلوقتي —
 *  علّق/فعل: motorUpdate() في loop()، و forceStop() بينادي motorBrake()
 *  بدل motorStop() عشان الإيقاف الإجباري يفرمل فعلاً.
 * ============================================================================
 */

#pragma once
#include <Arduino.h>
#include "01_Config.h"

/* ── خريطة بتات الـ 74HC595 (زي مكتبة AFMotor الرسمية بالظبط) ──────────── */
#define SHIELD_M1_A_BIT 2   // Q2 — اتجاه A للموتور M1
#define SHIELD_M1_B_BIT 3   // Q3 — اتجاه B للموتور M1
#define SHIELD_M2_A_BIT 1   // Q1 — اتجاه A للموتور M2
#define SHIELD_M2_B_BIT 4   // Q4 — اتجاه B للموتور M2

#define SOFT_START_STEP     15   // PWM increment per step during soft-start
#define SOFT_START_STEP_MS  40   // ms between soft-start steps (~250ms total)
#define BRAKE_HOLD_MS       250  // How long to hold (1,1) dynamic brake

static uint8_t       shieldLatchBits = 0;   // آخر حالة اتبعتت للـ 74HC595
static bool          motorPinsReady  = false;
static bool          motorRunning    = false;  // حالة السير الداخلية — متعدلهاش من بره الملف ده
static uint8_t       currentSpeed    = 0;
static bool          motorStarting   = false;
static bool          motorBraking    = false;
static unsigned long motorStepMs     = 0;
static unsigned long brakeStartMs    = 0;

/* بتبعت حالة الاتجاهات (shieldLatchBits) للـ 74HC595: 8 بتات بالترتيب MSB
 * أولاً على DATA ونبضة CLK مع كل بت، وبعدين نبضة LATCH واحدة بتحدّث الخروجات
 * دفعة واحدة — فمفيش لحظة الموتور شايف فيها حالة نص نص 
 * Send data to the 74HC595 shift register and latch it to the outputs.
 */
static void shieldLatchWrite() {
  digitalWrite(PIN_SHIELD_LATCH, LOW);
  digitalWrite(PIN_SHIELD_DATA, LOW);
  for (int8_t i = 7; i >= 0; i--) {
    digitalWrite(PIN_SHIELD_CLK, LOW);
    digitalWrite(PIN_SHIELD_DATA, bitRead(shieldLatchBits, i));
    digitalWrite(PIN_SHIELD_CLK, HIGH);
  }
  digitalWrite(PIN_SHIELD_LATCH, HIGH);
}

/* إعداد بينات الشيلد مرة واحدة أول ما أي دالة موتور تتنادى — عشان code.ino
 * ما يحتاجش ينادي دالة setup خاصة بالموتور */
static void motorPinsSetup() {
  if (motorPinsReady) return; // runs once
  pinMode(PIN_SHIELD_DATA,   OUTPUT);
  pinMode(PIN_SHIELD_CLK,    OUTPUT);
  pinMode(PIN_SHIELD_LATCH,  OUTPUT);
  pinMode(PIN_SHIELD_EN,     OUTPUT);
  pinMode(PIN_SHIELD_M1_PWM, OUTPUT);
  pinMode(PIN_SHIELD_M2_PWM, OUTPUT);

  digitalWrite(PIN_SHIELD_EN, LOW);   // خرج الـ 595 شغال دايماً (active LOW)
  shieldLatchBits = 0;                // الاتجاهات كلها متحررة
  shieldLatchWrite();
  analogWrite(PIN_SHIELD_M1_PWM, 0);  // السير يبدأ واقف دايماً
  analogWrite(PIN_SHIELD_M2_PWM, 0);
  motorPinsReady = true;
}

/* بتظبط بتّي الاتجاه وسرعة PWM لموتور واحد — النداء اللي بعدها shieldLatchWrite()
 * هو اللي بيبعت الحالة الجديدة للشريحة
 * Updates the 2 direction bits in shieldLatchBits for motor 1 or 2 using bitWrite() and sets its PWM speed (analogWrite)
 */
static void motorSet(uint8_t num, uint8_t inA, uint8_t inB, uint8_t speed) {
  if (num == 1) {
    bitWrite(shieldLatchBits, SHIELD_M1_A_BIT, inA);
    bitWrite(shieldLatchBits, SHIELD_M1_B_BIT, inB);
    analogWrite(PIN_SHIELD_M1_PWM, speed);
  } else {
    bitWrite(shieldLatchBits, SHIELD_M2_A_BIT, inA);
    bitWrite(shieldLatchBits, SHIELD_M2_B_BIT, inB);
    analogWrite(PIN_SHIELD_M2_PWM, speed);
  }
}

void motorRun() {
  motorPinsSetup();
  motorBraking  = false;
  currentSpeed  = 0;
  motorSet(1, HIGH, LOW, 0);
  motorSet(2, HIGH, LOW, 0);
  shieldLatchWrite();
  motorRunning  = true;
  motorStarting = true;
  motorStepMs   = millis();
  Serial.println(F("[MOTOR] Soft-Start"));
}

/* إيقاف عادي: الاتجاهات LOW مع PWM صفر = الموتور بيتحرر وبيزحلق شوية لحد
 * ما يقف (Coast) — ده للإيقاف التلقائي/الطبيعي (زي خلوص الحمل) */
void motorStop() {
  motorPinsSetup();
  motorSet(1, LOW, LOW, 0);
  motorSet(2, LOW, LOW, 0);
  shieldLatchWrite();
  motorRunning  = false;
  motorStarting = false;
  motorBraking  = false;
  currentSpeed  = 0;
  Serial.println(F("[MOTOR] Stopped"));
}


/*
 * Engages immediate Dynamic Braking on M1 and M2:
 *  - Cancels any active soft-start and marks the motor as no longer running.
 *  - Drives both direction inputs HIGH (1,1) with full PWM (255), shorting the
 *    motor terminals together inside the L293D to stop the belt without coasting.
 *  - Starts the BRAKE_HOLD_MS (250ms) timer so motorUpdate() releases the brake
 *    to motorStop() automatically.
 */
void motorBrake() {
  motorPinsSetup();
  motorStarting = false;
  motorRunning  = false;
  currentSpeed  = 0;
  motorSet(1, HIGH, HIGH, 255);     // Dynamic brake on M1: both inputs HIGH, full enable
  motorSet(2, HIGH, HIGH, 255);     // Dynamic brake on M2: both inputs HIGH, full enable
  shieldLatchWrite();               // Latch new direction bits to 74HC595
  motorBraking  = true;
  brakeStartMs  = millis();         // Track brake duration for auto-release in motorUpdate()
  Serial.println(F("[MOTOR] BRAKE (1,1)"));
}

/* بتتندى كل دورة loop: بتدير الفرملة المؤقتة + الإيقاف الإجباري + التدرّج الناعم */
void motorUpdate() {
  if (motorBraking && (millis() - brakeStartMs >= BRAKE_HOLD_MS)) {
    motorStop();
  }

  if (forceStopped) {
    if (motorRunning) motorBrake();
    return;
  }

  if (motorRequested && !motorRunning && !motorBraking) motorRun();
  if (!motorRequested && motorRunning)                  motorStop();

  if (motorStarting && motorRunning && (millis() - motorStepMs >= SOFT_START_STEP_MS)) {
    motorStepMs = millis();
    if (currentSpeed + SOFT_START_STEP >= MOTOR_SPEED) {
      currentSpeed  = MOTOR_SPEED;
      motorStarting = false;
    } else {
      currentSpeed += SOFT_START_STEP;
    }
    analogWrite(PIN_SHIELD_M1_PWM, currentSpeed);
    analogWrite(PIN_SHIELD_M2_PWM, currentSpeed);
  }
}
