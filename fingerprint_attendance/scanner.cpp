#include "scanner.h"

#include <Adafruit_Fingerprint.h>
#include <SoftwareSerial.h>

#include "config.h"
#include "ui.h"

namespace {

constexpr uint16_t RESULT_MS = 2000;

SoftwareSerial sensorSerial(PIN_SENSOR_RX, PIN_SENSOR_TX);
Adafruit_Fingerprint sensor(&sensorSerial);

const __FlashStringHelper *errorText(uint8_t status) {
  switch (status) {
    case FINGERPRINT_PACKETRECIEVEERR:
      return F("Comm Error");
    case FINGERPRINT_IMAGEFAIL:
      return F("Imaging Error");
    case FINGERPRINT_IMAGEMESS:
      return F("Image Too Messy");
    case FINGERPRINT_FEATUREFAIL:
    case FINGERPRINT_INVALIDIMAGE:
      return F("No Features");
    case FINGERPRINT_ENROLLMISMATCH:
      return F("Prints Differ");
    case FINGERPRINT_BADLOCATION:
      return F("Bad Location");
    case FINGERPRINT_FLASHERR:
      return F("Flash Error");
    default:
      return F("Unknown Error");
  }
}

// Shows the error, if there is one. Returns true when status is OK.
bool succeeded(uint8_t status) {
  if (status == FINGERPRINT_OK) {
    return true;
  }
  showMessage(errorText(status), F("Try Again"));
  delay(RESULT_MS);
  return false;
}

// Waits for a finger and extracts its features into the given sensor buffer.
// Returns false on error or if the user presses Back.
bool captureFinger(uint8_t buffer) {
  while (true) {
    if (isPressed(PIN_REGISTER_BACK)) {
      waitForRelease(PIN_REGISTER_BACK);
      return false;
    }
    const uint8_t status = sensor.getImage();
    if (status == FINGERPRINT_OK) {
      return succeeded(sensor.image2Tz(buffer));
    }
    if (status != FINGERPRINT_NOFINGER) {
      return succeeded(status);
    }
  }
}

}  // namespace

bool scannerBegin() {
  sensor.begin(SENSOR_BAUD);
  return sensor.verifyPassword();
}

ScanResult scanFinger(uint16_t &userId) {
  if (sensor.getImage() != FINGERPRINT_OK ||
      sensor.image2Tz() != FINGERPRINT_OK) {
    return ScanResult::NoFinger;
  }
  if (sensor.fingerFastSearch() != FINGERPRINT_OK) {
    return ScanResult::NoMatch;
  }
  userId = sensor.fingerID;
  return ScanResult::Match;
}

void waitForFingerRemoval() {
  while (sensor.getImage() != FINGERPRINT_NOFINGER) {
  }
}

void enrollFinger(uint8_t userId) {
  showUserId(userId, F("Place Finger"));
  if (!captureFinger(1)) {
    return;
  }

  showUserId(userId, F("Remove Finger"));
  delay(RESULT_MS);
  waitForFingerRemoval();

  showUserId(userId, F("Place Again"));
  if (!captureFinger(2)) {
    return;
  }

  if (succeeded(sensor.createModel()) && succeeded(sensor.storeModel(userId))) {
    showUserId(userId, F("Finger Stored"));
    delay(RESULT_MS);
  }
}

void deleteFinger(uint8_t userId) {
  showMessage(F("Please Wait"));
  if (succeeded(sensor.deleteModel(userId))) {
    showUserId(userId, F("Finger Deleted"));
    delay(RESULT_MS);
  }
}
