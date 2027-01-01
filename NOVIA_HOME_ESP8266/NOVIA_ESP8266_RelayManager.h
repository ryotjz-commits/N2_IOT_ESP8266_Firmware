#pragma once
#include <Wire.h>

// This module expects the main project to define:
// bool channelState[RELAY_COUNT];
// bool buttonStable[RELAY_COUNT], buttonLast[RELAY_COUNT];
// unsigned long buttonTimer[RELAY_COUNT];
// void applyChannel(uint8_t ch, bool state, bool publishMqtt = true);

static uint8_t pcf8574LastRead = 0xFF;
static bool pcf8574Ready = false;

static bool writePCF8574(uint8_t value) {
  Wire.beginTransmission(PCF8574_ADDR);
  Wire.write(value);
  return Wire.endTransmission() == 0;
}

static bool readPCF8574(uint8_t &value) {
  const uint8_t count = Wire.requestFrom((uint8_t)PCF8574_ADDR, (uint8_t)1);
  if (count != 1 || !Wire.available()) return false;
  value = (uint8_t)Wire.read();
  return true;
}

void setupRelayManagerESP8266() {
  // Set output latch LOW (OFF) before switching each pin to OUTPUT.
  for (uint8_t i = 0; i < RELAY_COUNT; ++i) {
    digitalWrite(relayPins[i], RELAY_OFF);
    pinMode(relayPins[i], OUTPUT);
    digitalWrite(relayPins[i], RELAY_OFF);
    channelState[i] = false;
  }
}

bool setupButtonManagerPCF8574() {
  Wire.begin(PCF8574_SDA, PCF8574_SCL);
  Wire.setClock(100000);

  // Write HIGH to P0..P3 to release PCF8574 quasi-bidirectional pins as inputs.
  // P4..P7 also remain HIGH and unused.
  if (!writePCF8574(0xFF)) {
    pcf8574Ready = false;
    return false;
  }

  delay(2);
  if (!readPCF8574(pcf8574LastRead)) {
    pcf8574Ready = false;
    return false;
  }

  const unsigned long now = millis();
  for (uint8_t i = 0; i < RELAY_COUNT; ++i) {
    const bool level = (pcf8574LastRead & (1U << buttonExpanderPins[i])) ? HIGH : LOW;
    buttonStable[i] = level;
    buttonLast[i] = level;
    buttonTimer[i] = now;
  }

  pcf8574Ready = true;
  return true;
}

void handleButtonsPCF8574() {
  if (!pcf8574Ready) return;

  uint8_t portValue = 0xFF;
  if (!readPCF8574(portValue)) return; // I2C error: ignore this sample safely.

  const unsigned long now = millis();
  for (uint8_t i = 0; i < RELAY_COUNT; ++i) {
    const bool reading = (portValue & (1U << buttonExpanderPins[i])) ? HIGH : LOW;

    if (reading != buttonLast[i]) {
      buttonTimer[i] = now;
      buttonLast[i] = reading;
    }

    if ((unsigned long)(now - buttonTimer[i]) >= DEBOUNCE_TIME &&
        reading != buttonStable[i]) {
      buttonStable[i] = reading;
      if (buttonStable[i] == LOW) {
        applyChannel(i, !channelState[i], true);
      }
    }
  }
}

bool isPCF8574Ready() {
  return pcf8574Ready;
}
