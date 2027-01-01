#pragma once
#include <Arduino.h>

// NOVIA HOME - ESP8266 NodeMCU V3 LoLin
// Relay module: ACTIVE HIGH
// Buttons: PCF8574, P0..P3 (active LOW)

#define RELAY_ON       HIGH
#define RELAY_OFF      LOW
#define RELAY_COUNT    4

// I2C bus for PCF8574: NodeMCU D2=GPIO4 SDA, D1=GPIO5 SCL.
#define PCF8574_SDA    D2
#define PCF8574_SCL    D1
#define PCF8574_ADDR   0x20  // A0/A1/A2 all GND; change to 0x21..0x27 if needed.

// Relay outputs avoid ESP8266 boot-strap pins and UART pins.
// CH1=D5(GPIO14), CH2=D6(GPIO12), CH3=D7(GPIO13), CH4=D0(GPIO16).
static const uint8_t relayPins[RELAY_COUNT] = {D5, D6, D7, D0};

// PCF8574 inputs P0..P3 correspond to channels 1..4.
static const uint8_t buttonExpanderPins[RELAY_COUNT] = {0, 1, 2, 3};

static const char* channelNames[RELAY_COUNT] = {
  "Lampu Depan", "Lampu Tengah", "Lampu Kamar", "Kipas Angin"
};

static const unsigned long DEBOUNCE_TIME = 50UL;
