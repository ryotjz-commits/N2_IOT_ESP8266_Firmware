#pragma once
#include <Arduino.h>

// N2 IOT - NodeMCU ESP8266 V3 LoLin
static constexpr uint8_t RELAY_COUNT = 4;
// Relay Active HIGH. D0/GPIO16 dipakai CH4; tidak digunakan saat boot.
static constexpr uint8_t RELAY_PINS[RELAY_COUNT] = {14, 12, 13, 16}; // D5,D6,D7,D0
// Tombol melalui PCF8574: P0..P3, aktif LOW.
static constexpr uint8_t PCF8574_ADDRESS = 0x20;
static constexpr uint8_t PCF8574_BUTTON_PINS[RELAY_COUNT] = {0, 1, 2, 3};
static constexpr uint8_t I2C_SDA_PIN = 4; // D2
static constexpr uint8_t I2C_SCL_PIN = 5; // D1
static constexpr bool RELAY_ACTIVE_HIGH = true;
static constexpr uint32_t BUTTON_DEBOUNCE_MS = 50;
static constexpr char AP_SSID[] = "N2 IOT";
static constexpr char AP_PASSWORD[] = "12345678";
static constexpr char AP_IP[] = "192.168.4.1";
static constexpr uint16_t WEB_PORT = 80;
static constexpr uint32_t WIFI_RETRY_MS = 15000;
static constexpr uint32_t NTP_SYNC_INTERVAL_MS = 3600000UL;
static constexpr char NTP_SERVER[] = "pool.ntp.org";
static constexpr long GMT_OFFSET_SEC = 7L * 3600L;
static constexpr int DAYLIGHT_OFFSET_SEC = 0;
