#pragma once

#include <Arduino.h>

// Push buttons (active low, internal pull-ups).
constexpr uint8_t PIN_REGISTER_BACK = A0;
constexpr uint8_t PIN_DELETE_OK = A1;
constexpr uint8_t PIN_FORWARD = A2;
constexpr uint8_t PIN_REVERSE = A3;

// Fingerprint sensor, named from the Arduino's side.
constexpr uint8_t PIN_SENSOR_RX = 2;
constexpr uint8_t PIN_SENSOR_TX = 3;

constexpr uint8_t PIN_BUZZER = 5;
constexpr uint8_t PIN_READY_LED = 7;

// 16x2 LCD in 4-bit mode.
constexpr uint8_t PIN_LCD_RS = 8;
constexpr uint8_t PIN_LCD_EN = 9;
constexpr uint8_t PIN_LCD_D4 = 10;
constexpr uint8_t PIN_LCD_D5 = 11;
constexpr uint8_t PIN_LCD_D6 = 12;
constexpr uint8_t PIN_LCD_D7 = 13;

constexpr uint32_t SERIAL_BAUD = 9600;
constexpr uint32_t SENSOR_BAUD = 57600;

// The Uno has 1024 bytes of EEPROM; attendance_log.cpp checks the log fits.
constexpr uint8_t MAX_USERS = 10;
constexpr uint8_t RECORDS_PER_USER = 25;
