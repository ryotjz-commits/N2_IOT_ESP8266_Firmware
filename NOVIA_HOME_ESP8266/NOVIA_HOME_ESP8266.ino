/*
 NOVIA HOME ESP8266 — integrated port candidate
 Board: NodeMCU V3 LoLin (ESP-12E)
 Relay: ACTIVE HIGH; buttons via PCF8574 P0..P3
*/
#include "NOVIA_ESP8266_Config.h"
#include "NOVIA_ESP8266_RelayManager.h"
#include "NOVIA_Core.h"
#include "NOVIA_Automation.h"
#include "NOVIA_ESP8266_NetworkManager.h"
#include "NOVIA_ESP8266_MQTTManager.h"
#include "NOVIA_Dashboard.h"
#include "NOVIA_Web.h"

void setup() {
  Serial.begin(115200);
  delay(300);
  Serial.println();
  Serial.println(F("=================================="));
  Serial.println(F(" NOVIA HOME ESP8266"));
  Serial.println(F(" NodeMCU V3 LoLin / PCF8574"));
  Serial.println(F("=================================="));

  setupRelayManagerESP8266();
  Serial.println(F("[NOVIA] RELAYS INITIALIZED OFF (ACTIVE HIGH)"));

  if (!setupButtonManagerPCF8574()) {
    Serial.println(F("[ERROR] PCF8574 NOT FOUND. Check 3.3V, GND, SDA=D2, SCL=D1, address=0x20."));
    // Continue in safe mode: relay control via web/MQTT remains possible.
  } else {
    Serial.println(F("[NOVIA] PCF8574 BUTTONS READY"));
  }

  clearLegacyAuthConfig();
  loadDeviceIdentity();
  loadWiFiConfig();
  loadMqttConfig();
  loadAPConfig();
  loadAutomationConfig();
  loadPersistentTimers();

  WiFi.persistent(false); // Credentials are stored by NOVIA in LittleFS.
  WiFi.setAutoReconnect(false); // Reconnect is controlled by NetworkManager backoff.
  WiFi.mode(WIFI_AP_STA);
  startTimeSync();
  startAccessPoint();
  setupWebServer();

  mqttBegin();

  if (wifiConfigured) connectWiFi();
  else Serial.println(F("[NOVIA] WIFI NOT CONFIGURED - USE NOVIA AP"));

  Serial.println(F("[NOVIA] SETUP COMPLETE"));
  setupLoopWatchdog();
}

void loop() {
  serviceWiFiScan();
  server.handleClient();
  handleButtonsPCF8574();
  handleWiFi();
  handleMqtt();
  handleAutomation();
  yield();
}
