/*
 * ============================================================================
 *  03_Motor.h — موتورا السير (M1 + M2) عبر شيلد L293D (جزء عبد الرحمن)
 * ============================================================================
 *  - الموتورين بيشتغلوا مع بعض بنفس السرعة والاتجاه — كده السير ماشي مستقيم
 *  - كل التحكم بيحصل من مكتبة AFMotor اللي بتدير الـ 74HC595 والـ PWM
 *    بتاعة الشيلد لوحدها — مفيش أي بين موتور هنا
 *  - الغذاء: باور الموتورات (9V) يدخل ترمينال +M في الشيلد، والـ 5V
 *    بتاعة الأردوينو بتغذي منطق الشيلد — والأرضيات متوصولة ببعض
 * ============================================================================
 */

#pragma once
#include <Arduino.h>
#include "01_Config.h"
#include "04_MotorBrake.h"   // الفرملة في ملف لوحدها — motorUpdate() هنا بتستخدمها

/* تشغيل السير: الموتورين مع بعض، اتجاه أمامي ثابت، وبالسرعة المحددة في Config */
void motorRun() {
  beltM1.setSpeed(MOTOR_SPEED);
  beltM2.setSpeed(MOTOR_SPEED);
  beltM1.run(FORWARD);
  beltM2.run(FORWARD);
  motorRunning = true;
}

/* إيقاف عادي: RELEASE = الموتورين بيترحروا وبيزحلقوا شوية لحد ما يقفوا */
void motorStop() {
  beltM1.run(RELEASE);
  beltM2.run(RELEASE);
  motorRunning = false;
}

/* بتتندى كل دورة loop: بتطبق الطلب الحالي — الإيقاف الإجباري = فرملة فورية
 * (motorBrake() جاية من 04_MotorBrake.h) */
void motorUpdate() {
  if (forceStopped) {
    if (motorRunning) motorBrake();
    return;
  }
  if (motorRequested && !motorRunning)  motorRun();
  if (!motorRequested && motorRunning)  motorStop();
}
