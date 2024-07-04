#include "attendance_log.h"

#include <EEPROM.h>

#include "config.h"

// EEPROM layout:
//   [format marker: 1 byte]
//   [record count: 1 byte per user]
//   [records: RECORDS_PER_USER Unix timestamps of 4 bytes per user]
namespace {

constexpr uint8_t FORMAT_MARKER = 0xA7;
constexpr int MARKER_ADDRESS = 0;
constexpr int COUNTS_ADDRESS = MARKER_ADDRESS + 1;
constexpr int RECORDS_ADDRESS = COUNTS_ADDRESS + MAX_USERS;
constexpr int RECORD_SIZE = sizeof(uint32_t);
constexpr int LOG_END =
    RECORDS_ADDRESS + MAX_USERS * RECORDS_PER_USER * RECORD_SIZE;

static_assert(LOG_END <= E2END + 1, "Attendance log does not fit in EEPROM");

int countAddress(uint8_t userId) { return COUNTS_ADDRESS + userId - 1; }

int recordAddress(uint8_t userId, uint8_t index) {
  return RECORDS_ADDRESS +
         ((userId - 1) * RECORDS_PER_USER + index) * RECORD_SIZE;
}

void printRecord(uint8_t userId, uint8_t index) {
  uint32_t timestamp;
  EEPROM.get(recordAddress(userId, index), timestamp);
  const DateTime time(timestamp);

  char text[26];
  snprintf_P(text, sizeof(text), PSTR("T->%02u:%02u:%02u D->%02u/%02u/%04u"),
             time.hour(), time.minute(), time.second(), time.day(),
             time.month(), time.year());
  Serial.print(text);
}

}  // namespace

void logBegin() {
  if (EEPROM.read(MARKER_ADDRESS) != FORMAT_MARKER) {
    logClear();
  }
}

void logClear() {
  for (uint8_t userId = 1; userId <= MAX_USERS; userId++) {
    EEPROM.update(countAddress(userId), 0);
  }
  EEPROM.update(MARKER_ADDRESS, FORMAT_MARKER);
}

bool logAppend(uint8_t userId, const DateTime &time) {
  if (userId < 1 || userId > MAX_USERS) {
    return false;
  }
  const uint8_t count = EEPROM.read(countAddress(userId));
  if (count >= RECORDS_PER_USER) {
    return false;
  }
  // The count goes last, so losing power mid-write cannot expose a bad record.
  EEPROM.put(recordAddress(userId, count), time.unixtime());
  EEPROM.update(countAddress(userId), count + 1);
  return true;
}

void logPrint() {
  Serial.print(F("S.No."));
  for (uint8_t userId = 1; userId <= MAX_USERS; userId++) {
    char heading[27];
    snprintf_P(heading, sizeof(heading), PSTR(" User ID%-18u"), userId);
    Serial.print(heading);
  }
  Serial.println();

  for (uint8_t index = 0; index < RECORDS_PER_USER; index++) {
    char number[6];
    snprintf_P(number, sizeof(number), PSTR("%02u   "), index + 1);
    Serial.print(number);
    for (uint8_t userId = 1; userId <= MAX_USERS; userId++) {
      Serial.print(' ');
      if (index < EEPROM.read(countAddress(userId))) {
        printRecord(userId, index);
      } else {
        Serial.print(F("-------------------------"));
      }
    }
    Serial.println();
  }
}
