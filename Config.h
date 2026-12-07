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

// بينات عبد الرحمن — الكود ده بيستخدمها
#define PIN_MOTOR_ENA    5    // L293D EN1,2 — سرعة الموتور PWM
#define PIN_MOTOR_IN1    7    // L293D IN1 — اتجاه
#define PIN_MOTOR_IN2    8    // L293D IN2 — اتجاه
#define PIN_BTN_STOP     2    // SW1 زر الإيقاف الإجباري
#define PIN_BTN_RESUME   3    // SW2 زر الاستئناف الإجباري
// شاشة LCD I2C على A4 (SDA) و A5 (SCL) — ثابتة في الأردوينو أونو

// بينات عبد الله — محجوزة هنا عشان ما نخبطش في بعض (كوده هو اللي هيستخدمها)
#define PIN_BTN_RESET    4    // SW3 تصفير العدّاد
#define PIN_IR_ENTRANCE  10   // IR1 حساس الحمل عند بداية السير
#define PIN_IR_EXIT      11   // IR2 حساس العد عند النهاية
#define PIN_COLOR_S2     A0   // TCS3200 S2 — اختيار الفلتر
#define PIN_COLOR_S3     A1   // TCS3200 S3 — اختيار الفلتر
#define PIN_COLOR_OUT    A2   // TCS3200 OUT — نبضات اللون
#define PIN_SERVO_PUSHER 6    // SERVO1 سيرفو الدفع (المنتج المعيب)
#define PIN_SERVO_GATE   9    // SERVO2 سيرفو بوابة الفرز (bin A / bin B)
#define PIN_BUZZER       12   // BZ1 البيزر
#define PIN_LED_ALERT    A3   // D1 LED التنبيه الأحمر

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
