/*
 * ============================================================================
 *  Motor.h — موتور السير الرئيسي + الدرايفر L293D (جزء عبد الرحمن)
 * ============================================================================
 *  التوصيل حسب الـ Schematic:
 *    - تغذية الموتور 9V تدخل VS (pin 8) والـ VSS (pin 16) بـ 5V اللوحة
 *    - الدرايفر بيضيع حوالي 2.6V، فموتور 6V بيشوف حوالي 6.4V على السرعة
 *      الكاملة — عشان كده السرعة محدودة في Config.h بـ MOTOR_SPEED
 *    - لازم: 100uF بين VS و GND، و 100nF على أطراف الموتور، وكل الأرضيات معاً
 * ============================================================================
 */

#pragma once
#include <Arduino.h>
#include "01_Config.h"

bool motorRunning = false;   // حالة الموتور الداخلية — متعدلهاش من بره الملف ده

/* تشغيل الموتور باتجاه أمامي ثابت وبالسرعة المحددة في Config.h */
void motorRun() {
  digitalWrite(PIN_MOTOR_IN1, HIGH);
  digitalWrite(PIN_MOTOR_IN2, LOW);
  analogWrite(PIN_MOTOR_ENA, MOTOR_SPEED);
  motorRunning = true;
}

/* إيقاف الموتور: EN صفر مع المدخلات صفر = بيتحرر بأمان (Coast) */
void motorStop() {
  analogWrite(PIN_MOTOR_ENA, 0);
  digitalWrite(PIN_MOTOR_IN1, LOW);
  digitalWrite(PIN_MOTOR_IN2, LOW);
  motorRunning = false;
}

/* بتتندى كل دورة loop: بتطبق الطلب الحالي، والإيقاف الإجباري بيلغي أي طلب */
void motorUpdate() {
  if (forceStopped) {
    if (motorRunning) motorStop();
    return;
  }
  if (motorRequested && !motorRunning)  motorRun();
  if (!motorRequested && motorRunning)  motorStop();
}
