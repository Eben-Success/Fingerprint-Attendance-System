# Fingerprint Attendance System

Standalone biometric attendance logger for the Arduino Uno (ATmega328P). An optical fingerprint sensor identifies the user, a DS3231 real-time clock supplies the timestamp, and each record is written to on-chip EEPROM, so the log survives power loss. Records are exported over USB serial.

## Circuit

![Circuit diagram: Arduino Uno wired to the fingerprint sensor, real-time clock, 16x2 LCD, four push buttons, LED and buzzer](resources/fingerprint-attendance-circuit-diagram.jpg)

| Component | Interface | Arduino pins |
| --- | --- | --- |
| R305/R307 fingerprint sensor | Software UART, 57600 baud | Sensor TX → D2, sensor RX → D3 |
| DS3231 real-time clock | I²C | SDA → A4, SCL → A5 |
| 16x2 character LCD | 4-bit parallel | RS → D8, EN → D9, D4–D7 → D10–D13 |
| Register/Back, Delete/OK, Forward, Reverse | Active-low inputs, internal pull-ups | A0, A1, A2, A3 |
| Buzzer | Digital output | D5 |
| Ready LED | Digital output | D7 |

### R307 pinout

The R307 can replace the R305 shown above. Connect pins 1–4; the firmware does not use the touch-sense pins (5 and 6).

<img src="resources/R307-Fingerprint-Scanner-Pinout-2-800x602.png" alt="R307 pinout: 1 +5V, 2 GND, 3 TXD, 4 RXD, 5 touch sense, 6 touch sense power" width="560">

## Firmware

The main loop refreshes the clock display, polls the sensor and services the buttons. Matching runs on the sensor, which stores the fingerprint templates and returns the matched ID. Pins, baud rates and capacity limits are set in [`config.h`](fingerprint_attendance/config.h).

### EEPROM layout

| Offset (bytes) | Size (bytes) | Contents |
| --- | --- | --- |
| 0 | 1 | Format marker; a mismatch at boot initializes an empty log |
| 1 | 10 | Record count, one byte per user |
| 11 | 1000 | 10 users × 25 records × 4-byte Unix timestamp |

The log uses 1011 of the 1024 available bytes, and a compile-time assertion rejects any configuration that does not fit. The record count is written after the timestamp, so a power failure mid-write cannot expose a partial record.

## Build and upload

1. In the Arduino IDE Library Manager, install **Adafruit Fingerprint Sensor Library** (2.1.2), **RTClib** (2.1.1, with its dependencies) and **LiquidCrystal** (1.0.7).
2. Open [`fingerprint_attendance.ino`](fingerprint_attendance/fingerprint_attendance.ino), select **Arduino Uno** and upload.

## Operation

| Function | Procedure |
| --- | --- |
| Record attendance | Touch the sensor while the ready LED is on |
| Enroll a fingerprint | Press Register, select an ID with Forward/Reverse, press OK, then scan the finger twice as prompted |
| Delete a fingerprint | Press Delete, select an ID and press OK; attendance records are retained |
| Export the log | Open the Serial Monitor at 9600 baud, then hold Register during reset |
| Clear the log | Hold Delete during reset; fingerprint templates are retained |

## Serial output

![Serial Monitor showing exported attendance records, one column per user](resources/attendance_interface.jpg)

Each column is a user and each row a record, formatted as `T->HH:MM:SS D->DD/MM/YYYY`; dashes mark empty slots. This capture is from an earlier firmware version with 30 rows. Its invalid dates came from an EEPROM overflow that the current layout eliminates.

## Image credits

Circuit diagram: [How2Electronics](https://how2electronics.com). R307 pinout: [CIRCUITSTATE](https://www.circuitstate.com) / vishnumaiea.in.
