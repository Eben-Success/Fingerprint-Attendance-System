#pragma once

#include <RTClib.h>

// Attendance records, kept in EEPROM so they survive power loss.

// Prepares the EEPROM, clearing it if it does not hold a log in this format.
void logBegin();

// Erases every attendance record.
void logClear();

// Stores a record. Returns false if the user ID is invalid or has no room left.
bool logAppend(uint8_t userId, const DateTime &time);

// Prints all records to the serial port, one column per user.
void logPrint();
