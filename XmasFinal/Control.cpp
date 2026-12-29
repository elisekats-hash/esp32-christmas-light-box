#include <Arduino.h>
#include <IRremote.hpp>
#include <cstring>
#include "Control.h"

static const char* lastCommand = nullptr;
static unsigned long lastRepeatMillis = 0;
static unsigned long lastPacketMillis = 0;
static const unsigned long REPEAT_INTERVAL = 180;
static const unsigned long REPEAT_TIMEOUT = 350;

static bool isRepeatableCommand(const char* command) {
  return command &&
    (strcmp(command, "VOL+") == 0 ||
     strcmp(command, "VOL-") == 0 ||
     strcmp(command, "UP") == 0 ||
     strcmp(command, "DOWN") == 0);
}

static const char* decodeCommand(uint32_t rawData) {
  switch (rawData) {
    case 0xBA45FF00: return "POWER";
    case 0xB847FF00: return "FUNC/STOP";
    case 0xB946FF00: return "VOL+";
    case 0xBB44FF00: return "FAST BACK";
    case 0xBF40FF00: return "PAUSE";
    case 0xBC43FF00: return "FAST FORWARD";
    case 0xF807FF00: return "DOWN";
    case 0xEA15FF00: return "VOL-";
    case 0xF609FF00: return "UP";
    case 0xE619FF00: return "EQ";
    case 0xF20DFF00: return "ST/REPT";
    case 0xE916FF00: return "0";
    case 0xF30CFF00: return "1";
    case 0xE718FF00: return "2";
    case 0xA15EFF00: return "3";
    case 0xF708FF00: return "4";
    case 0xE31CFF00: return "5";
    case 0xA55AFF00: return "6";
    case 0xBD42FF00: return "7";
    case 0xAD52FF00: return "8";
    case 0xB54AFF00: return "9";
    default: return nullptr;
  }
}

void controlSetup() {
  // Match the successful standalone receiver test.
  IrReceiver.begin(SIGNAL_LINE, DISABLE_LED_FEEDBACK);
  lastCommand = nullptr;
  lastRepeatMillis = lastPacketMillis = 0;
  Serial.println("IR Receiver Initialized on D3");
}

const char* controlUpdate() {
  if (!IrReceiver.decode()) return nullptr;

  unsigned long now = millis();
  uint32_t rawData = IrReceiver.decodedIRData.decodedRawData;
  bool isRepeat = IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT;
  IrReceiver.resume();

  const char* decoded = decodeCommand(rawData);

  // A newly decoded *different* button wins over a repeat flag.
  if (decoded && lastCommand && strcmp(decoded, lastCommand) != 0) {
    isRepeat = false;
  }

  if (isRepeat) {
    if (!lastCommand || now - lastPacketMillis > REPEAT_TIMEOUT) {
      lastCommand = nullptr;
      return nullptr;
    }
    lastPacketMillis = now;
    if (!isRepeatableCommand(lastCommand) ||
        now - lastRepeatMillis < REPEAT_INTERVAL) {
      return nullptr;
    }
    lastRepeatMillis = now;
    return lastCommand;
  }

  lastCommand = decoded;
  lastPacketMillis = lastRepeatMillis = now;
  if (!decoded) {
    Serial.print("Unmapped IR code: 0x");
    Serial.println(rawData, HEX);
  }
  return decoded;
}
