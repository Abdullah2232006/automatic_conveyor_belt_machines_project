/*
 * ============================================================================
 *  02_LCD_Display.h — شاشة LCD 16x2 I2C (جزء عبد الرحمن)
 * ============================================================================
 *  السطر الأول: حالة النظام (لو الإيقاف الإجباري شغال بيعرض Force Stopped
 *  بدل أي حالة تانية)
 *  السطر الثاني: عدد كل لون — R أحمر / G أخضر (bin A) / B أزرق (bin B)
 *
 *  التوصيل: الشاشة I2C على A4 (SDA) و A5 (SCL) — ثابتة في الأردوينو أونو
 *  وبتعدّي فوق الشيلد من الرأسات جنب A4/A5
 *  ملاحظة: لو الشاشة سوداء وبيضاء نصين — غيّر LCD_ADDR في 01_Config.h لـ 0x3F
 * ============================================================================
 */

#pragma once
#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <string.h>
#include "01_Config.h"

LiquidCrystal_I2C lcd(LCD_ADDR, 16, 2);

/* بتطبع نص وبتكمل بمسافات لحد 16 حرف — بتمسح بقايا النص القديم بدون وميض */
void lcdPrintLine16(const char* text) {
  int len = strlen(text);
  if (len > 16) len = 16;
  lcd.print(text);
  for (int i = len; i < 16; i++) lcd.print(' ');
}

/* بتطبع رقم العدّاد في 3 خانات ثابتة عشان الأرقام ما تزحلقش على بعضها */
void lcdPrintCount3(unsigned int n) {
  if (n > 999) n = 999;
  if (n < 100) lcd.print(' ');
  if (n < 10)  lcd.print(' ');
  lcd.print(n);
}

/* إعداد الشاشة ورسالة الترحيب */
void lcdSetup() {
  lcd.init();
  lcd.backlight();
  lcdPrintLine16("Conveyor Belt");
  lcd.setCursor(0, 1);
  lcdPrintLine16("Control Module");
}

/* بتتندى كل دورة loop وبتعيد الرسم كل LCD_UPDATE_MS فقط */
void lcdUpdate() {
  static unsigned long lastMs = 0;
  if (millis() - lastMs < LCD_UPDATE_MS) return;
  lastMs = millis();

  /* السطر الأول: الحالة */
  lcd.setCursor(0, 0);
  if (forceStopped) lcdPrintLine16("Force Stopped");
  else              lcdPrintLine16(STATUS_TEXT[sysStatus]);

  /* السطر الثاني: عدد كل لون (14 حرف + مسافتين = 16 بالظبط) */
  lcd.setCursor(0, 1);
  lcd.print("R");
  lcdPrintCount3(countRed);
  lcd.print(" G");
  lcdPrintCount3(countGreen);
  lcd.print(" B");
  lcdPrintCount3(countBlue);
  lcd.print("  ");
}
