#pragma once

/*
  NOVIA HOME - ESP8266 Network Manager
  Port of NOVIA_Network.h for ESP8266 NodeMCU V3 LoLin.

  Required before including this file:
    - ESP8266WiFi.h
    - PubSubClient + ArduinoJson + BearSSL (MQTT TLS)
    - NOVIA_Config.h globals / declarations
    - NoviaStorageManager preferences adapter

  Keeps the original AP+STA and bounded-retry behavior.
*/

// AP CONFIGURATION LOAD / SAVE
void clearLegacyAuthConfig() {
  preferences.begin("novia", false);
  preferences.remove("authSalt");
  preferences.remove("authHash");
  preferences.remove("blynk_tid");
  preferences.remove("blynk_tname");
  preferences.remove("blynk_token");
  preferences.end();
}

void loadAPConfig() {
  preferences.begin("novia", true);
  apSSID = preferences.getString("ap_ssid", DEFAULT_AP_SSID);
  apPASS = preferences.getString("ap_pass", DEFAULT_AP_PASS);
  preferences.end();

  if (apSSID == "Novia-home-esp82" && apPASS == "Noke0710") {
    apSSID = DEFAULT_AP_SSID; apPASS = DEFAULT_AP_PASS;
    preferences.begin("novia", false); preferences.putString("ap_ssid", apSSID); preferences.putString("ap_pass", apPASS); preferences.end();
  }
  if (apSSID.length() == 0 || apSSID.length() > 32) apSSID = DEFAULT_AP_SSID;
  if (apPASS.length() < 8 || apPASS.length() > 63) apPASS = DEFAULT_AP_PASS;

  Serial.print(F("[NOVIA] AP SSID LOADED: "));
  Serial.println(apSSID);
}

void saveAPConfig(String ssid, String pass) {
  if (ssid.length() == 0 || ssid.length() > 32 || (pass.length() > 0 && pass.length() < 8) || pass.length() > 63) {
    Serial.println(F("[NOVIA] AP CONFIG REJECTED: invalid SSID/PASSWORD"));
    return;
  }

  preferences.begin("novia", false);
  preferences.putString("ap_ssid", ssid);
  preferences.putString("ap_pass", pass);
  preferences.end();

  apSSID = ssid;
  apPASS = pass;
  Serial.println(F("[NOVIA] AP CONFIG SAVED TO LITTLEFS"));
}

// AP+STA: local AP remains available even if the router/internet is offline.
void startAccessPoint() {
  WiFi.mode(WIFI_AP_STA);
  WiFi.softAPConfig(apIP, apGateway, apSubnet);

  bool started = WiFi.softAP(apSSID.c_str(), apPASS.c_str());
  if (started) {
    Serial.println(F("[NOVIA] AP STARTED - AP + STA MODE"));
    Serial.print(F("[NOVIA] AP SSID: "));
    Serial.println(apSSID);
    Serial.print(F("[NOVIA] AP BROWSER URL: http://"));
    Serial.println(WiFi.softAPIP());
  } else {
    Serial.println(F("[NOVIA] ERROR: SOFT AP START FAILED"));
  }
}

// ROUTER WIFI CONFIGURATION
void loadWiFiConfig() {
  preferences.begin("novia", true);
  wifiSSID = preferences.getString("ssid", "");
  wifiPASS = preferences.getString("pass", "");
  preferences.end();

  wifiConfigured = wifiSSID.length() > 0;
  Serial.println(F("[NOVIA] WIFI CONFIG LOADED"));
  if (wifiConfigured) {
    Serial.print(F("[NOVIA] SSID: "));
    Serial.println(wifiSSID);
  }
}

void saveWiFiConfig(String ssid, String pass) {
  if (ssid.length() == 0 || ssid.length() > 32 || pass.length() > 63) {
    Serial.println(F("[NOVIA] WIFI CONFIG REJECTED: invalid SSID/PASSWORD"));
    return;
  }

  preferences.begin("novia", false);
  preferences.putString("ssid", ssid);
  preferences.putString("pass", pass);
  preferences.end();

  wifiSSID = ssid;
  wifiPASS = pass;
  wifiConfigured = true;

  if (scanRunning) {
    WiFi.scanDelete();
    scanRunning = false;
  }

  // ESP8266 core uses the one-argument disconnect overload.
  // false means do not power down the radio; SoftAP stays available.
  WiFi.disconnect(false);
  wifiRetryExponent = 0;
  wifiRetryInterval = WIFI_RETRY_BASE_MS;
  lastWiFiAttempt = millis() - WIFI_RETRY_BASE_MS;
  Serial.println(F("[NOVIA] WIFI CONFIG SAVED TO LITTLEFS; router connection will start shortly"));
}

void connectWiFi() {
  if (!wifiConfigured || scanRunning) return;

  if (WiFi.getMode() != WIFI_AP_STA) WiFi.mode(WIFI_AP_STA);
  Serial.println(F("[NOVIA] STARTING ROUTER WIFI (NOVIA AP REMAINS ACTIVE)"));
  WiFi.begin(wifiSSID.c_str(), wifiPASS.c_str());
  lastWiFiAttempt = millis();
}

void handleWiFi() {
  static bool staConnectedLogged = false;
  static unsigned long lastAPCheck = 0;
  const unsigned long now = millis();

  if ((unsigned long)(now - lastAPCheck) >= 10000UL) {
    lastAPCheck = now;
    if (WiFi.getMode() != WIFI_AP_STA || WiFi.softAPIP() != apIP) {
      Serial.println(F("[NOVIA] SOFTAP NOT READY - RESTORING AP+STA"));
      startAccessPoint();
    }
  }

  if (!wifiConfigured) return;

  if (WiFi.status() == WL_CONNECTED) {
    if (!staConnectedLogged) {
      Serial.println(F("[NOVIA] ROUTER WIFI CONNECTED"));
      Serial.print(F("[NOVIA] ROUTER IP / BROWSER URL: http://"));
      Serial.println(WiFi.localIP());
      Serial.print(F("[NOVIA] NOVIA AP URL: http://"));
      Serial.println(WiFi.softAPIP());
      Serial.print(F("[NOVIA] GATEWAY: "));
      Serial.println(WiFi.gatewayIP());
      staConnectedLogged = true;
    }
    wifiRetryExponent = 0;
    wifiRetryInterval = WIFI_RETRY_BASE_MS;
    return;
  }

  if (staConnectedLogged) {
    Serial.println(F("[NOVIA] ROUTER WIFI DISCONNECTED - LOCAL AP CONTROL STILL ACTIVE"));
    staConnectedLogged = false;
    wifiRetryExponent = 0;
    wifiRetryInterval = WIFI_RETRY_BASE_MS;
    lastWiFiAttempt = now;
  }

  if (scanRunning) return;

  if ((unsigned long)(now - lastWiFiAttempt) >= wifiRetryInterval) {
    Serial.printf("[NOVIA] WIFI RETRY (next interval %lu ms)\n", wifiRetryInterval);
    connectWiFi();
    if (wifiRetryExponent < 4) ++wifiRetryExponent;
    wifiRetryInterval = WIFI_RETRY_BASE_MS << wifiRetryExponent;
    if (wifiRetryInterval > WIFI_RETRY_MAX_MS) wifiRetryInterval = WIFI_RETRY_MAX_MS;
  }
}

// PER-DEVICE IDENTITY
void loadDeviceIdentity() {
  preferences.begin("novia", true);
  deviceName = preferences.getString("device_name", "NOVIA HOME");
  preferences.end();

  deviceName.trim();
  if (deviceName.length() == 0 || deviceName.length() > 24) deviceName = "NOVIA HOME";

  Serial.print(F("[NOVIA] DEVICE NAME LOADED: "));
  Serial.println(deviceName);
  Serial.print(F("[NOVIA] DEVICE MAC: "));
  Serial.println(WiFi.macAddress());
}

void saveDeviceIdentity(const String &name) {
  String cleanName = name;
  cleanName.trim();
  if (cleanName.length() == 0 || cleanName.length() > 24) return;

  for (size_t i = 0; i < cleanName.length(); ++i) {
    const char c = cleanName[i];
    if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
          (c >= '0' && c <= '9') || c == ' ' || c == '-' || c == '_')) return;
  }

  preferences.begin("novia", false);
  preferences.putString("device_name", cleanName);
  preferences.end();
  deviceName = cleanName;
  Serial.print(F("[NOVIA] DEVICE NAME SAVED: "));
  Serial.println(deviceName);
}

// MQTT credentials are stored in LittleFS; the broker endpoint defaults to EMQX TLS.
void loadMqttConfig() {
  preferences.begin("novia", true);
  String h=preferences.getString("mqtt_host", "zfff819f.aka.ap-southeast-1.emqxsl.com");
  uint16_t port=(uint16_t)preferences.getUInt("mqtt_port", 8883);
  String id=preferences.getString("mqtt_device", "esp2");
  String u=preferences.getString("mqtt_user", "");
  String pw=preferences.getString("mqtt_pass", "");
  preferences.end();
  mqttHost=h; mqttPort=port ? port : 8883; mqttDeviceId=id; mqttUser=u; mqttPass=pw;
  mqttConfigured = mqttHost.length()>0 && mqttPort==8883 && mqttDeviceId=="esp2" && mqttUser.length()>0 && mqttPass.length()>0;
  Serial.printf("[MQTT] CONFIG %s; device=%s host=%s:%u\n", mqttConfigured?"READY":"NEEDS USER/PASSWORD", mqttDeviceId.c_str(), mqttHost.c_str(), mqttPort);
}

void saveMqttConfig(String host, uint16_t port, String user, String pass) {
  host.trim(); user.trim(); pass.trim();
  if(!host.length() || host.length()>253 || port!=8883 || !user.length() || user.length()>128 || !pass.length() || pass.length()>256) return;
  preferences.begin("novia", false);
  preferences.putString("mqtt_host",host); preferences.putUInt("mqtt_port",port);
  preferences.putString("mqtt_device","esp2"); preferences.putString("mqtt_user",user); preferences.putString("mqtt_pass",pass);
  preferences.end();
  mqttDisconnect();
  mqttHost=host; mqttPort=port; mqttDeviceId="esp2"; mqttUser=user; mqttPass=pass; mqttConfigured=true;
  lastMqttAttempt=0; mqttRetryExponent=0; mqttRetryInterval=MQTT_RETRY_BASE_MS;
  mqttBegin();
  Serial.println(F("[MQTT] Configuration saved; reconnect queued."));
}
