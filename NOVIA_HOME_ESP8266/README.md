# N2 IOT — ESP8266 NodeMCU V3 port (MQTT migration candidate)

Target: NodeMCU V3 LoLin ESP-12E / ESP8266. This source is a migration candidate and has **not yet been compiled or tested on physical hardware**. Do not treat it as a verified release.

## Hardware mapping
- Relay ACTIVE HIGH: CH1 D5/GPIO14, CH2 D6/GPIO12, CH3 D7/GPIO13, CH4 D0/GPIO16.
- PCF8574 address 0x20; P0-P3 active LOW; SDA D2/GPIO4; SCL D1/GPIO5.
- AP defaults: SSID `N2 IOT`, password `12345678`, IP `192.168.4.1`. Previously saved AP credentials in LittleFS are preserved.

## MQTT
- Broker default: `zfff819f.aka.ap-southeast-1.emqxsl.com:8883`.
- TLS verification uses the bundled DigiCert Global Root G2 trust anchor.
- Device ID fixed to `esp2`.
- Subscribe: `novia/esp2/cmd/#`. Publish: `novia/esp2/state/relay`, `status`, `automation`, `ack`.
- Username/password are configured from the local dashboard under MQTT EMQX TLS and stored in LittleFS.
- Libraries: PubSubClient and ArduinoJson 6.

## Build
Use Arduino CLI with ESP8266 core 3.1.2 and libraries PubSubClient 2.8 and ArduinoJson 6.21.5. Board FQBN: `esp8266:esp8266:nodemcuv2`. GitHub Actions workflow is provided to perform the cloud build.

## Validation status
The Blynk client/API integration has been replaced in the firmware control path with MQTT; dashboard MQTT configuration is present. MQTT relay, sync, timer-start/cancel, and schedule command handlers are implemented. However, compile validation and physical EMQX/relay/PCF8574 tests remain mandatory. The current environment has no `arduino-cli`, ESP8266 board core, or installed Arduino libraries, so no successful build is claimed.
