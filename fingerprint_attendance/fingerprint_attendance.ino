// Fingerprint attendance system for the Arduino Uno.
// See config.h for pins and limits.

#include <RTClib.h>

#include "attendance_log.h"
#include "config.h"
#include "scanner.h"
#include "ui.h"

RTC_DS3231 rtc;

void halt(const __FlashStringHelper *problem) {
  Serial.println(problem);
  showMessage(problem, F("Check Wiring"));
  while (true) {
  }
}

// Holding a button while the board starts exports or clears the log.
void handleStartupButtons() {
  if (isPressed(PIN_REGISTER_BACK)) {
    showMessage(F("Please Wait"), F("Sending Data..."));
    beep(500);
    logPrint();
    waitForRelease(PIN_REGISTER_BACK);
  }
  if (isPressed(PIN_DELETE_OK)) {
    showMessage(F("Please Wait"), F("Clearing Log..."));
    logClear();
    waitForRelease(PIN_DELETE_OK);
    showMessage(F("Log Cleared"));
    delay(1000);
  }
}

void recordAttendance(uint16_t userId) {
  setReadyLed(false);
  beep(100);

  if (userId > MAX_USERS) {
    showMessage(F("Unknown User"));
  } else if (logAppend(userId, rtc.now())) {
    showUserId(userId, F("Registered"));
  } else {
    showUserId(userId, F("Log Full"));
  }

  delay(1500);
  waitForFingerRemoval();  // One touch makes one record.
  setReadyLed(true);
}

void handleMenuButtons() {
  if (isPressed(PIN_REGISTER_BACK)) {
    waitForRelease(PIN_REGISTER_BACK);
    const uint8_t userId = selectUserId();
    if (userId != 0) {
      enrollFinger(userId);
    }
  } else if (isPressed(PIN_DELETE_OK)) {
    waitForRelease(PIN_DELETE_OK);
    const uint8_t userId = selectUserId();
    if (userId != 0) {
      deleteFinger(userId);
    }
  }
}

void setup() {
  Serial.begin(SERIAL_BAUD);
  uiBegin();
  logBegin();
  handleStartupButtons();

  showMessage(F("Fingerprint"), F("Attendance"));
  delay(2000);

  if (!scannerBegin()) {
    halt(F("Sensor Not Found"));
  }
  if (!rtc.begin()) {
    halt(F("RTC Not Found"));
  }
  if (rtc.lostPower()) {
    // Fall back to the time this sketch was compiled.
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }

  beep(100);
  setReadyLed(true);
}

void loop() {
  showClock(rtc.now());

  uint16_t userId;
  switch (scanFinger(userId)) {
    case ScanResult::Match:
      recordAttendance(userId);
      break;
    case ScanResult::NoMatch:
      showMessage(F("Finger Not Found"), F("Try Again"));
      delay(2000);
      break;
    case ScanResult::NoFinger:
      break;
  }

  handleMenuButtons();
}
