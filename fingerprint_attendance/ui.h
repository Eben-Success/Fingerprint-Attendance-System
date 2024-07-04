#pragma once

#include <RTClib.h>

// LCD, push buttons, buzzer and ready LED.

void uiBegin();

// Replaces the LCD contents. Each line holds up to 16 characters.
void showMessage(const __FlashStringHelper *line1,
                 const __FlashStringHelper *line2 = nullptr);
void showUserId(uint8_t userId, const __FlashStringHelper *line2);
void showClock(const DateTime &time);

void beep(uint16_t durationMs);
void setReadyLed(bool on);

bool isPressed(uint8_t buttonPin);
void waitForRelease(uint8_t buttonPin);

// Lets the user pick an ID with the buttons. Returns 0 if they go back.
uint8_t selectUserId();
