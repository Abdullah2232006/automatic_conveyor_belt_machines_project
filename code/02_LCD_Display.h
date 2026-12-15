/*
 * ============================================================================
 *  LCD_Display.h — شاشة LCD 16x2 I2C (جزء عبد الرحمن)
 * ============================================================================
 *  السطر الأول: حالة النظام (لو الإيقاف الإجباري شغال بيعرض Force Stopped
 *  بدل أي حالة تانية)
 *  السطر الثاني: عدد كل لون — R أحمر / G أخضر (bin A) / B أزرق (bin B)
 *
 *  ملاحظة: لو الشاشة سوداء وبيضاء نصين — غيّر LCD_ADDR في Config.h لـ 0x3F
 * ============================================================================
 */

#pragma once
#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <stdio.h>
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
  if (forceStopped)   lcdPrintLine16("Force Stopped");
  else if (servoBusy) lcdPrintLine16("Sorting - Wait");
  else                lcdPrintLine16(STATUS_TEXT[sysStatus]);

  /* Row 2: compact color counts (R:<red>|G:<green>|B:<blue>), padded to 16 chars */
  char line2[17];
  snprintf(line2, sizeof(line2), "R:%u-G:%u-B:%u", countRed, countGreen, countBlue);
  lcd.setCursor(0, 1);
  lcdPrintLine16(line2);
}
