/*
 * ============================================================================
 *  Config.h — ملف الاتفاق الوحيد بين أعضاء الفريق
 * ============================================================================
 *  القاعدة: أي بين، أو متغير مشترك، أو إعداد بيتعدل في الملف ده فقط.
 *  باقي الملفات بتقرأ من هنا ولا أحد يكتب بين في ملف تاني — كده مستحيل
 *  يخبط حد في حد.
 *
 *  ── عقد الدمج بين عبد الرحمن (التحكم والعرض) وعبد الله (الحساسات والفرز) ──
 *  عبد الرحمن كتب: الموتور (Motor.h) + الشاشة (LCD_Display.h) + الأزرار
 *  والإيقاف/الاستئناف الإجباري (ColorSorter.ino).
 *  عبد الله هيكتب: حساس اللون + حساسات IR + السيرفو + العدّ + البيزر والـ LED،
 *  والاتصال بين الجزئين بيحصل عبر اللي في الملف ده بالظبط:
 *
 *    1) العد: عبد الله يزوّد countRed / countGreen / countBlue مباشرة،
 *       والشاشة بتعرضهم لوحدها — مش محتاج يكلم عبد الرحمن
 *    2) الحالة: عبد الله يبلغ بـ setSysStatus(STATUS_RUNNING) أو
 *       STATUS_AUTO_STOPPED (السير خلوص) أو STATUS_OBSTACLE (منتج أحمر)
 *    3) الموتور: عبد الله يطلب بـ requestMotorRun() / requestMotorStop()
 *       حسب الحمل والعائق — والإيقاف الإجباري بيلغي أي طلب منهم
 *    4) القفل: قبل أي حركة سيرفو أو تنبيه، عبد الله يتأكد إن forceStopped
 *       == false — لو true معناها النظام مقفول بزر الإيقاف الإجباري
 * ============================================================================
 */

#pragma once
#include <Arduino.h>

/* ── (1) الإعدادات ─────────────────────────────────────────────────────── */

#define DEMO_MODE       1     // 1 = تجربة مستقلة بلا حساسات عبد الله | 0 = بعد الدمج
#define LCD_ADDR        0x27  // عنوان شاشة I2C (لو الشاشة سوداء جرّب 0x3F)
#define MOTOR_SPEED     190   // سرعة السير 0..255 — لا تتجاوز 230 (مصدر 9V وموتور 6V)
#define BTN_DEBOUNCE_MS 50    // تنعيم ارتجاج الأزرار
#define LCD_UPDATE_MS   250   // الشاشة بتتحدث كل ربع ثانية

/* ── (2) البينات — حسب الـ Schematic Rev 3 (conveyor_belt_wired_L293D) ── */
/* الأزرار INPUT_PULLUP بدون مقاومات خارجية (الضغط يعطي LOW)              */

/*
=====================================================================================================================
This code is written for L293D IC, which we don't have
We use the L293D motor driver uno-style shield with 74HC595 shift registers
=====================================================================================================================
*/

// بينات عبد الرحمن — الكود ده بيستخدمها
// #define PIN_MOTOR_ENA    5    // L293D EN1,2 — سرعة الموتور PWM
// #define PIN_MOTOR_IN1    7    // L293D IN1 — اتجاه
// #define PIN_MOTOR_IN2    8    // L293D IN2 — اتجاه
// #define PIN_BTN_STOP     2    // SW1 زر الإيقاف الإجباري
// #define PIN_BTN_RESUME   3    // SW2 زر الاستئناف الإجباري
// شاشة LCD I2C على A4 (SDA) و A5 (SCL) — ثابتة في الأردوينو أونو


// --- Motor Driver: Shift register pins ---
#define PIN_SHIELD_CLK    4   // DIR_CLK   — Shift register clock
#define PIN_SHIELD_EN     7   // DIR_EN    — Output enable (active LOW)
#define PIN_SHIELD_DATA   8   // DIR_SER   — Serial data
#define PIN_SHIELD_LATCH  12  // DIR_LATCH — Latch

// --- Motor Driver: Motor PWM pins ---
#define PIN_SHIELD_M1_PWM 11  // M1 speed (PWM)
#define PIN_SHIELD_M2_PWM 3   // M2 speed (PWM)


// --- Alert / Emergency / Buttons ---
#define PIN_ALERT    5   // D1 LED التنبيه الأحمر
#define BTN_FORCE_STOP    6   // D6:  Emergency / Force Stop button
#define BTN_RESUME        2   // D2:  Force Resume button (INT0)
#define PIN_BTN_RESET    13    // SW3 تصفير العدّاد

// --- Servo Pins ---
#define SERVO1_PIN        10  // D10: Box 1 gate servo
#define SERVO2_PIN        9   // D9:  Box 2 gate servo
#define SERVO3_PIN        A3  // A3:  Box 3 gate servo

// --- 16x2 I2C LCD Display ---
#define LCD_SDA_PIN       A4  // A4:  I2C Serial Data
#define LCD_SCL_PIN       A5  // A5:  I2C Serial Clock
#define LCD_I2C_ADDR      0x27
#define LCD_COLS          16
#define LCD_ROWS          2

// --- TCS3200 Color Sensor (S0 tied to 5V, S1 tied to GND) ---
#define TCS_S2_PIN        A0  // A0:  Color filter select S2
#define TCS_S3_PIN        A1  // A1:  Color filter select S3
#define TCS_OUT_PIN       A2  // A2:  Square-wave frequency output

/* ── (3) الحالة المشتركة وعدّادات الألوان ──────────────────────────────── */

enum SysStatus {
  STATUS_RUNNING,        // السير شغال طبيعي
  STATUS_AUTO_STOPPED,   // إيقاف تلقائي: السير خلوص
  STATUS_OBSTACLE        // عائق مكتشف (منتج أحمر)
};

// نص كل حالة على الشاشة (الإيقاف الإجباري ليه نصه الخاص جوه كود الشاشة)
const char* const STATUS_TEXT[] = {
  "Running",        // STATUS_RUNNING
  "Auto Stopped",   // STATUS_AUTO_STOPPED
  "Obstacle!"       // STATUS_OBSTACLE
};

volatile bool forceStopped   = false;                // الإيقاف الإجباري — الجميع يقرأها
volatile SysStatus sysStatus = STATUS_AUTO_STOPPED;  // عبد الله يغيرها بـ setSysStatus
volatile bool motorRequested = false;                // عبد الله يطلبها بدوال الطلب

// عدّادات الألوان — عبد الله يزوّدها في كود العدّ عنده
unsigned int countRed = 0;
unsigned int countGreen = 0;
unsigned int countBlue = 0;

/* ── (4) دوال صغيرة بتغير الحالة المشتركة — عبد الله يناديها ───────────── */

void setSysStatus(SysStatus s) { sysStatus = s; }
void requestMotorRun()  { motorRequested = true;  }
void requestMotorStop() { motorRequested = false; }
