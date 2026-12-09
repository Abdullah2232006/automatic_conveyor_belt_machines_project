/*
 * ============================================================================
 *  04_MotorBrake.h — فرملة السير — ملف لوحده
 * ============================================================================
 *  - شيلد L293D مفيهوش فرملة كهربائية حقيقية (Dynamic Brake) زي الـ L293D
 *    المنفصل، فالفرملة هنا = نبضة اتجاه عكسي قصيرة بتقف حركة السير فوراً،
 *    وبعدها بنحرر الموتورين. المدة والسرعة بتتظبط من 01_Config.h
 *    (BRAKE_SPEED و BRAKE_TIME_MS)
 *  - مين بيناديها: forceStop() في code.ino، و motorUpdate() في 03_Motor.h
 *    بتتأكد إن السير اتفرمل أول ما forceStopped تبقى true من أي حد
 * ============================================================================
 */

#pragma once
#include <Arduino.h>
#include "01_Config.h"

/* فرملة السير: نبضة عكسية قصيرة ثم تحرير — السير بيقف في اللحظة */
void motorBrake() {
  beltM1.setSpeed(BRAKE_SPEED);
  beltM2.setSpeed(BRAKE_SPEED);
  beltM1.run(BACKWARD);
  beltM2.run(BACKWARD);
  delay(BRAKE_TIME_MS);        // نبضة عكسية قصيرة بتوقف حركة السير
  beltM1.run(RELEASE);
  beltM2.run(RELEASE);
  beltM1.setSpeed(MOTOR_SPEED);
  beltM2.setSpeed(MOTOR_SPEED);
  motorRunning = false;        // من 01_Config.h — السير بقى واقف
}
