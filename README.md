# Fingerprint Attendance System

An Arduino Uno attendance logger. Users touch a fingerprint sensor, and the time and date are saved to EEPROM, ready to export over USB. It holds 10 users with 25 records each.

![Assembled prototype](resources/components.png)

## Wiring

| Part | Arduino pins |
| --- | --- |
| R305/R307 fingerprint sensor | TX → D2, RX → D3 |
| DS3231 real-time clock | SDA → A4, SCL → A5 |
| 16x2 LCD (4-bit mode) | RS → D8, EN → D9, D4–D7 → D10–D13 |
| Register/Back, Delete/OK, Forward, Reverse buttons | A0, A1, A2, A3 (other side to GND) |
| Buzzer | D5 |
| Ready LED | D7 |

See also the [circuit diagram](https://how2electronics.com/wp-content/uploads/2019/01/fingerprint-attendance-circuit-diagram.jpg) and [R307 pinout](https://www.circuitstate.com/wp-content/uploads/2021/05/R307-Fingerprint-Scanner-Pinout-2-800x602.png).

## Setup

1. In the Arduino IDE, open **Library Manager** and install **Adafruit Fingerprint Sensor Library**, **RTClib** (accept its dependencies) and **LiquidCrystal**.
2. Open [`fingerprint_attendance.ino`](fingerprint_attendance/fingerprint_attendance.ino), select **Arduino Uno** and upload.

## Usage

| Action | How |
| --- | --- |
| Record attendance | Touch the sensor while the LED is on |
| Enroll a finger | Press Register, pick an ID with Forward/Reverse, press OK, then follow the LCD |
| Delete a finger | Press Delete, pick an ID, press OK (its attendance records are kept) |
| Export the log | Open the Serial Monitor at 9600 baud, then hold Register while pressing reset |
| Clear the log | Hold Delete while pressing reset (enrolled fingers are kept) |

Example export, captured with an earlier version that had 30 rows and a storage bug, since fixed, that caused the invalid dates:

![Attendance log in the Serial Monitor](resources/attendance_interface.jpg)

## Code

| File | Purpose |
| --- | --- |
| [`fingerprint_attendance.ino`](fingerprint_attendance/fingerprint_attendance.ino) | Startup and main loop |
| [`config.h`](fingerprint_attendance/config.h) | Pins and limits |
| [`scanner.cpp`](fingerprint_attendance/scanner.cpp) | Fingerprint matching, enrollment and deletion |
| [`attendance_log.cpp`](fingerprint_attendance/attendance_log.cpp) | EEPROM storage and export |
| [`ui.cpp`](fingerprint_attendance/ui.cpp) | LCD, buttons, buzzer and LED |
