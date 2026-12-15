/*
 * ============================================================================
 * Holds all configuration variables of the system
 * ============================================================================
 */

#pragma once
#include <Arduino.h>

/* ── (1) الإعدادات ─────────────────────────────────────────────────────── */

#define DEMO_MODE       0     // 1 = تجربة مستقلة بلا حساسات عبد الله | 0 = بعد الدمج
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

/*
=========================
Calibration data
=========================
*/
// Old calibration data
// #define TCS_R_MIN  101
// #define TCS_R_MAX  283
// #define TCS_G_MIN  90
// #define TCS_G_MAX  259
// #define TCS_B_MIN  59
// #define TCS_B_MAX  173

// Current calibration data
#define TCS_R_MIN 110
#define TCS_R_MAX 264
#define TCS_G_MIN 122
#define TCS_G_MAX 253
#define TCS_B_MIN 80
#define TCS_B_MAX 180

/*
=========================
TCS3200 Configurations
=========================
*/

#define TCS_DETECT_THRESHOLD 50  // Below this (0..255) = empty belt
#define TCS_COLOR_MARGIN     15  // Min gap (highest - 2nd highest) to reject white/grey
#define TCS_CONFIRM_READS    2   // Consecutive matching reads required before sorting
#define TCS_SAMPLES          5   // Samples averaged per channel in tcsRead()
#define TCS_DEMO_INTERVAL_MS 2000
#define TCS_COOLDOWN_MS      500  // Ignore same item while passing sensor


/*
=========================
Servo Configurations
=========================
*/

#define SERVO_HOME_ANGLE    10
#define SERVO_ACTIVE_ANGLE  75
#define SERVO_HOLD_MS       2500
/*
 * Alert and Emergency Configurations
 * NOTE: ALERT_BLINK_MS and ALERT_BLINK_COUNT were only used by the commented-out
 * STATUS_OBSTACLE handler in code.ino. Kept commented out until obstacle
 * detection is re-introduced.
 */
// #define ALERT_BLINK_MS 500
// #define ALERT_BLINK_COUNT 2

/*
==============================
System Status
==============================
*/

enum SysStatus {
  STATUS_READY,          // السير جاهز
  STATUS_RUNNING,        // السير شغال طبيعي
  STATUS_OBSTACLE,
  STATUS_SENSOR_ERR
};

// نص كل حالة على الشاشة (الإيقاف الإجباري ليه نصه الخاص جوه كود الشاشة)
const char* const STATUS_TEXT[] = {
  "Ready",          // STATUS_READY
  "Running",        // STATUS_RUNNING
  // "Obstacle!",   // Commented out with STATUS_OBSTACLE to keep STATUS_TEXT[] indices aligned
  "Sensor Error!"
};

volatile SysStatus sysStatus = STATUS_READY;
void setSysStatus(SysStatus s) { sysStatus = s; }

/*
==============================
Color Status
==============================
*/

enum ProductColor {
  COLOR_NONE,
  COLOR_RED,
  COLOR_GREEN,
  COLOR_BLUE
};

volatile ProductColor detectedColor = COLOR_NONE;
void setColorState(ProductColor color) { detectedColor = color; } 

/*
==============================
Shared Variables
==============================
*/
volatile bool forceStopped   = false;
volatile bool motorRequested = false;
volatile bool servoBusy      = false;

// color counts
unsigned int countRed = 0;
unsigned int countGreen = 0;
unsigned int countBlue = 0;

/*
==============================
Motor Control
==============================
*/
void requestMotorRun()  { motorRequested = true;  }
void requestMotorStop() { motorRequested = false; }
