#include "ui.h"

#include <LiquidCrystal.h>

#include "config.h"

namespace {

constexpr uint8_t LCD_COLUMNS = 16;
constexpr uint8_t LCD_ROWS = 2;
constexpr uint8_t DEBOUNCE_MS = 30;

LiquidCrystal lcd(PIN_LCD_RS, PIN_LCD_EN, PIN_LCD_D4, PIN_LCD_D5, PIN_LCD_D6,
                  PIN_LCD_D7);

}  // namespace

void uiBegin() {
  pinMode(PIN_REGISTER_BACK, INPUT_PULLUP);
  pinMode(PIN_DELETE_OK, INPUT_PULLUP);
  pinMode(PIN_FORWARD, INPUT_PULLUP);
  pinMode(PIN_REVERSE, INPUT_PULLUP);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_READY_LED, OUTPUT);
  lcd.begin(LCD_COLUMNS, LCD_ROWS);
}

void showMessage(const __FlashStringHelper *line1,
                 const __FlashStringHelper *line2) {
  lcd.clear();
  lcd.print(line1);
  if (line2 != nullptr) {
    lcd.setCursor(0, 1);
    lcd.print(line2);
  }
}

void showUserId(uint8_t userId, const __FlashStringHelper *line2) {
  showMessage(F("ID: "), line2);
  lcd.setCursor(4, 0);
  lcd.print(userId);
}

void showClock(const DateTime &time) {
  // Overwrites in place, padded to full width, to avoid flicker.
  char line[LCD_COLUMNS + 1];
  snprintf_P(line, sizeof(line), PSTR("Time: %02u:%02u:%02u  "), time.hour(),
             time.minute(), time.second());
  lcd.setCursor(0, 0);
  lcd.print(line);
  snprintf_P(line, sizeof(line), PSTR("Date: %02u/%02u/%04u"), time.day(),
             time.month(), time.year());
  lcd.setCursor(0, 1);
  lcd.print(line);
}

void beep(uint16_t durationMs) {
  digitalWrite(PIN_BUZZER, HIGH);
  delay(durationMs);
  digitalWrite(PIN_BUZZER, LOW);
}

void setReadyLed(bool on) { digitalWrite(PIN_READY_LED, on ? HIGH : LOW); }

bool isPressed(uint8_t buttonPin) { return digitalRead(buttonPin) == LOW; }

void waitForRelease(uint8_t buttonPin) {
  delay(DEBOUNCE_MS);
  while (isPressed(buttonPin)) {
  }
  delay(DEBOUNCE_MS);
}

uint8_t selectUserId() {
  uint8_t userId = 1;
  showMessage(F("Select ID:"));

  while (true) {
    lcd.setCursor(0, 1);
    lcd.print(userId);
    lcd.print(' ');  // Clears the second digit when going from 10 to 9 or 1.

    if (isPressed(PIN_FORWARD)) {
      userId = userId < MAX_USERS ? userId + 1 : 1;
      waitForRelease(PIN_FORWARD);
    } else if (isPressed(PIN_REVERSE)) {
      userId = userId > 1 ? userId - 1 : MAX_USERS;
      waitForRelease(PIN_REVERSE);
    } else if (isPressed(PIN_DELETE_OK)) {
      waitForRelease(PIN_DELETE_OK);
      return userId;
    } else if (isPressed(PIN_REGISTER_BACK)) {
      waitForRelease(PIN_REGISTER_BACK);
      return 0;
    }
  }
}
