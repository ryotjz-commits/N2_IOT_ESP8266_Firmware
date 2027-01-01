/*
 NOVIA HOME ESP8266 PORT — configuration
 Target: ESP8266 NodeMCU V3 LoLin (ESP-12E)
 Relay module: ACTIVE HIGH (HIGH=ON, LOW=OFF)
 Buttons: PCF8574 P0..P3, active LOW
*/
#pragma once

#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <LittleFS.h>
#include <Wire.h>
#include <PubSubClient.h>
#include <WiFiClientSecureBearSSL.h>
#include <ArduinoJson.h>
#include <time.h>
#include "NOVIA_ESP8266_PinPlan.h"
#include "NOVIA_ESP8266_StorageManager.h"

// Network configuration
static const char DEFAULT_AP_SSID[] = "N2 IOT esp82";
static const char DEFAULT_AP_PASS[] = "Noke0710";
String apSSID = DEFAULT_AP_SSID;
String apPASS = DEFAULT_AP_PASS;
IPAddress apIP(192,168,4,1);
IPAddress apGateway(192,168,4,1);
IPAddress apSubnet(255,255,255,0);
ESP8266WebServer server(80);
NoviaStorageManager preferences;

// Timing configuration
const unsigned long WIFI_RETRY_BASE_MS = 5000UL;
const unsigned long WIFI_RETRY_MAX_MS = 60000UL;
const unsigned long MQTT_RETRY_BASE_MS = 3000UL;
const unsigned long MQTT_RETRY_MAX_MS = 60000UL;
const unsigned long STATUS_INTERVAL = 1000UL;
const unsigned long STATS_SAVE_INTERVAL = 3600000UL;
const long GMT_OFFSET_SECONDS = 7L * 3600L;
const int DAYLIGHT_OFFSET_SECONDS = 0;
unsigned long lastWiFiAttempt = 0;
uint8_t wifiRetryExponent = 0;
unsigned long wifiRetryInterval = WIFI_RETRY_BASE_MS;
unsigned long lastMqttAttempt = 0;
uint8_t mqttRetryExponent = 0;
unsigned long mqttRetryInterval = MQTT_RETRY_BASE_MS;
unsigned long lastStatusLog = 0;
unsigned long lastStatsSave = 0;
unsigned long lastTimerPersist = 0;
unsigned long timerDeadline[4] = {0,0,0,0};
bool timerTarget[4] = {false,false,false,false};
uint32_t timerPausedRemainingMs[4] = {0,0,0,0};
uint32_t timerSavedSeconds[4] = {0,0,0,0};
uint32_t timerEpochDeadline[4] = {0,0,0,0};
bool timerEpochRecovered[4] = {false,false,false,false};
unsigned long timerEpochPendingSince[4] = {0,0,0,0};
unsigned long onStartedAt[4] = {0,0,0,0};
uint32_t totalOnSeconds[4] = {0,0,0,0};
bool scheduleEnabled[4] = {false,false,false,false};
uint16_t scheduleOnMinute[4] = {0,0,0,0};
uint16_t scheduleOffMinute[4] = {0,0,0,0};
bool autoMode = false;
int lastScheduleMinute = -1;

bool channelState[4] = {false,false,false,false};
bool buttonStable[4] = {HIGH,HIGH,HIGH,HIGH};
bool buttonLast[4] = {HIGH,HIGH,HIGH,HIGH};
unsigned long buttonTimer[4] = {0,0,0,0};
String wifiSSID = "";
String wifiPASS = "";
bool wifiConfigured = false;
String mqttHost = "zfff819f.aka.ap-southeast-1.emqxsl.com";
uint16_t mqttPort = 8883;
String mqttDeviceId = "esp2";
String mqttUser = "";
String mqttPass = "";
bool mqttConfigured = false;
String deviceName = "NOVIA HOME";
bool scanRunning = false;

// ESP8266-compatible wall-clock helper. The ESP32 getLocalTime() helper is
// not assumed to exist. timeoutMs is intentionally short at existing call sites.
bool noviaGetLocalTime(struct tm *info, uint32_t timeoutMs = 5) {
  if (!info) return false;
  const unsigned long started = millis();
  time_t now = time(nullptr);
  while (now < 8 * 3600 * 2 && (uint32_t)(millis() - started) < timeoutMs) {
    delay(1);
    now = time(nullptr);
  }
  if (now < 8 * 3600 * 2) return false;
  return localtime_r(&now, info) != nullptr;
}

// Function declarations shared by modules.
void applyChannel(uint8_t ch, bool state, bool publishMqtt = true);
void syncAllChannels();
void loadWiFiConfig();
void saveWiFiConfig(String ssid, String pass);
void loadMqttConfig();
void loadDeviceIdentity();
void saveDeviceIdentity(const String &name);
void saveMqttConfig(String host, uint16_t port, String user, String pass);
void loadAPConfig();
void saveAPConfig(String ssid, String pass);
void startAccessPoint();
void connectWiFi();
void handleWiFi();
void handleMqtt();
void setupWebServer();
void handleState();
void handleSetChannel();
void handleScanStart();
void handleScanStatus();
void handleSaveWiFi();
void handleMqttConfig();
void mqttBegin();
void mqttDisconnect();
void mqttPublishRelayState();
void handleRoot();
bool requireLocalClient();
void handleSaveAP();
void handleStatusLog();
void setupLoopWatchdog();
void loadAutomationConfig();
void saveAutomationConfig();
void handleAutomation();
void loadPersistentTimers();
void handlePersistentTimerRecovery();
void persistActiveTimerRemainders();
void savePersistentTimer(uint8_t index, uint32_t seconds, uint32_t epochDeadline);
void serviceWiFiScan();
