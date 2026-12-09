// /*
//  * ============================================================================
//  *  Motor.h — موتور السير الرئيسي + الدرايفر L293D (جزء عبد الرحمن)
//  * ============================================================================
//  *  التوصيل حسب الـ Schematic:
//  *    - تغذية الموتور 9V تدخل VS (pin 8) والـ VSS (pin 16) بـ 5V اللوحة
//  *    - الدرايفر بيضيع حوالي 2.6V، فموتور 6V بيشوف حوالي 6.4V على السرعة
//  *      الكاملة — عشان كده السرعة محدودة في Config.h بـ MOTOR_SPEED
//  *    - لازم: 100uF بين VS و GND، و 100nF على أطراف الموتور، وكل الأرضيات معاً
//  * ============================================================================
//  */

#pragma once
#include <Arduino.h>
#include "01_Config.h"

// bool motorRunning = false;   // حالة الموتور الداخلية — متعدلهاش من بره الملف ده

// /* تشغيل الموتور باتجاه أمامي ثابت وبالسرعة المحددة في Config.h */
// void motorRun() {
//   digitalWrite(PIN_MOTOR_IN1, HIGH);
//   digitalWrite(PIN_MOTOR_IN2, LOW);
//   analogWrite(PIN_MOTOR_ENA, MOTOR_SPEED);
//   motorRunning = true;
// }

// /* إيقاف الموتور: EN صفر مع المدخلات صفر = بيتحرر بأمان (Coast) */
// void motorStop() {
//   Serial.println(F("[MOTOR] Stopped"));
// }

// /* بتتندى كل دورة loop: بتطبق الطلب الحالي، والإيقاف الإجباري بيلغي أي طلب */
// void motorUpdate() {
//   if (forceStopped) {
//     if (motorRunning) motorStop();
//     return;
//   }
//   if (motorRequested && !motorRunning)  motorRun();
//   if (!motorRequested && motorRunning)  motorStop();
// }

// /*
//  * ============================================================================
//  *  الفكرة: عشان نقف السير فوراً بدل ما نسيبه يزحلق، بنقفل أطراف الموتور على
//  *  بعض جوه الـ L293D (Dynamic Brake): IN1 = HIGH و IN2 = HIGH مع EN شغال —
//  *  فالموتور بيتفرمل في اللحظة ويفضل ثابت مايزحلقش طول فترة الإيقاف.
//  *
//  *  ملاحظة — ده مش نفس الإيقاف العادي في Motor.h:
//  *    - motorStop()  (في Motor.h)      = Coast: بيتحرر وبيزحلق شوية — للإيقاف العادي
//  *    - motorBrake() (هنا)             = Brake: فرملة فورية — للإيقاف الإجباري SW1
//  *
//  *  مين بيناديها: forceStop() في ColorSorter.ino، و motorUpdate() في Motor.h
//  *  بتتأكد إن الموتور اتفرمل أول ما forceStopped تبقى true من أي حد.
//  * ============================================================================
//  */

// /* فرملة كهربائية فورية: السير بيقف في اللحظة بدل ما يزحلق وياخد مسافة.
//  * الوضع ده آمن على الـ L293D وبيفضل ثابت: السير يفضل واقف مايزحلقش */
// void motorBrake() {
//   digitalWrite(PIN_MOTOR_IN1, HIGH);
//   digitalWrite(PIN_MOTOR_IN2, HIGH);
//   digitalWrite(PIN_MOTOR_ENA, HIGH);   // EN لازم يفضل شغال عشان الفرملة تتفعل
//   motorRunning = false;                // من Config.h — الموتور بقى واقف
// }

#if AbdullahTest

bool motorRunning = false;

void motorRun() {
  motorRunning = true;
  Serial.println(F("[MOTOR DEMO] Running"));
}

void motorStop() {
  motorRunning = false;
  Serial.println(F("[MOTOR DEMO] Stopped"));
}

void motorBrake() {
  motorRunning = false;
  Serial.println(F("[MOTOR DEMO] Braked"));
}

void motorUpdate() {
  if (forceStopped) {
    if (motorRunning) motorStop();
    return;
  }
  if (motorRequested && !motorRunning) motorRun();
  if (!motorRequested && motorRunning) motorStop();
}

#else
Serial.println(F("[MOTOR DEMO] Disabled — set AbdullahTest = 1 in Config.h to enable"));

#endif