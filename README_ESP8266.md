# N2 IOT - ESP8266 NodeMCU V3 LoLin

Varian port ESP8266 yang dipisahkan dari firmware ESP32. Source ESP32 asli tidak diubah.

## Hardware

- Board: NodeMCU 1.0 (ESP-12E Module) / LoLin V3
- Relay: 4 channel, Active HIGH
- Relay CH1..CH4: D5/GPIO14, D6/GPIO12, D7/GPIO13, D0/GPIO16
- PCF8574: alamat I2C 0x20 (A0/A1/A2 ke GND)
- PCF8574 P0..P3: tombol CH1..CH4, tombol aktif LOW ke GND
- SDA: D2/GPIO4; SCL: D1/GPIO5
- AP: N2 IOT / 12345678 / 192.168.4.1

## Build

GitHub Actions workflow `Build N2 IOT ESP8266` mengompilasi untuk `esp8266:esp8266:nodemcuv2`.

Atau gunakan Arduino CLI:

```bash
arduino-cli core install esp8266:esp8266@3.1.2
arduino-cli lib install ArduinoJson@6.21.5
arduino-cli lib install PubSubClient
arduino-cli compile --fqbn esp8266:esp8266:nodemcuv2 .
```

## Catatan porting

- Preferences/NVS diganti dengan LittleFS key-value storage.
- Activity log disimpan pada LittleFS, maksimum 24 kejadian.
- Tombol fisik dibaca melalui PCF8574.
- MQTT TLS menggunakan BearSSL trust anchors dan sertifikat CA yang dikonfigurasi dari dashboard.
- MQTT topic/payload `novia/{deviceId}/...` sengaja dipertahankan untuk kompatibilitas protokol APK yang ada.
- Fitur AP+STA, dashboard, relay, timer, schedule, backup/restore, dan log dibawa dari basis source yang diberikan.
- Firmware ini belum dinyatakan teruji pada perangkat fisik. Pastikan hasil GitHub Actions berhasil sebelum flashing, lalu uji relay, PCF8574, AP/STA, TLS MQTT, timer, dan jadwal.

## Wiring caution

GPIO16/D0 memiliki perilaku boot yang berbeda dari pin GPIO biasa. Pastikan rangkaian relay tidak menarik pin D0 ke level yang mengganggu boot. Gunakan driver/relay board yang kompatibel dengan logika 3.3V. Jangan memberi 5V ke pin GPIO NodeMCU.
