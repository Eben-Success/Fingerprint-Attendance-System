#pragma once

#include <Arduino.h>

// R305/R307 fingerprint sensor.

enum class ScanResult : uint8_t { NoFinger, NoMatch, Match };

// Returns false if the sensor does not respond.
bool scannerBegin();

// Checks the sensor once. Sets userId only when the result is Match.
ScanResult scanFinger(uint16_t &userId);

void waitForFingerRemoval();

// Both show their progress and outcome on the LCD.
void enrollFinger(uint8_t userId);
void deleteFinger(uint8_t userId);
