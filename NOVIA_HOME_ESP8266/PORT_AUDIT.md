# ESP8266 MQTT port audit

- [x] Target-specific ESP8266 pin mapping.
- [x] Relay polarity set ACTIVE HIGH.
- [x] PCF8574 P0-P3 input mapping retained.
- [x] Blynk client include/callbacks removed from active firmware source.
- [x] MQTT EMQX TLS client uses BearSSL trust anchor.
- [x] MQTT device identity `esp2`; `cmd/#` subscribe and `state/*` publish topics.
- [x] Dashboard MQTT host/port/user/password configuration endpoint.
- [x] LittleFS persistence for MQTT credentials.
- [ ] Arduino CLI compile on ESP8266 core 3.1.2.
- [ ] Validate broker ACL and TLS handshake against live EMQX.
- [ ] Hardware test relays and PCF8574.
- [ ] End-to-end Android app command/telemetry test.

This audit intentionally does not claim build or device validation.
