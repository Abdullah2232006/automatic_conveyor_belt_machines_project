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
#define AbdullahTest 1
/*
===============
Pinout Mapping
===============
*/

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
#define SERVORED_PIN      10  // D10: Red box gate servo
#define SERVOGREEN_PIN    9   // D9:  Green box gate servo
#define SERVOBLUE_PIN     A3  // A3:  Blue box gate servo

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

/*
=========================
TCS3200 Configurations
=========================
*/

// Dummy Calibration data.
// #TODO: Replace with real calibration values from TCS3200 sensor after calibration
#define TCS_R_MIN  25
#define TCS_R_MAX  180
#define TCS_G_MIN  30
#define TCS_G_MAX  200
#define TCS_B_MIN  20
#define TCS_B_MAX  170

#define TCS_DETECT_THRESHOLD 50  // Below this (0..255) = empty belt
#define TCS_DEMO_INTERVAL_MS 2000

/*
=========================
TCS3200 Configurations
=========================
*/

#define SERVO_HOME_ANGLE    10
#define SERVO_ACTIVE_ANGLE  85
#define SERVO_HOLD_MS       1500

/* ── (3) الحالة المشتركة وعدّادات الألوان ──────────────────────────────── */

enum SysStatus {
  STATUS_READY,          // السير جاهز / خلوص
  STATUS_RUNNING,        // السير شغال طبيعي
  STATUS_OBSTACLE,
  STATUS_SENSOR_ERR
};

enum ProductColor {
  COLOR_NONE,
  COLOR_RED,
  COLOR_GREEN,
  COLOR_BLUE
};

volatile ProductColor detectedColor = COLOR_NONE;
void setColorState(ProductColor color) { detectedColor = color; } 

// نص كل حالة على الشاشة (الإيقاف الإجباري ليه نصه الخاص جوه كود الشاشة)
const char* const STATUS_TEXT[] = {
  "Running",        // STATUS_RUNNING
  "Ready",          // STATUS_READY
  "Obstacle!",      // STATUS_OBSTACLE
  "Sensor Error!"
};

volatile bool forceStopped   = false;                // الإيقاف الإجباري — الجميع يقرأها
volatile SysStatus sysStatus = STATUS_READY;         // عبد الله يغيرها بـ setSysStatus
volatile bool motorRequested = false;                // عبد الله يطلبها بدوال الطلب

// عدّادات الألوان — عبد الله يزوّدها في كود العدّ عنده
unsigned int countRed = 0;
unsigned int countGreen = 0;
unsigned int countBlue = 0;

/* ── (4) دوال صغيرة بتغير الحالة المشتركة — عبد الله يناديها ───────────── */

void setSysStatus(SysStatus s) { sysStatus = s; }
void requestMotorRun()  { motorRequested = true;  }
void requestMotorStop() { motorRequested = false; }
