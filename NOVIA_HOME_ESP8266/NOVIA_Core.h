#pragma once

// ============================================================
// 11. LOOP TASK WATCHDOG
// ============================================================

void setupLoopWatchdog() {
  // ESP8266 Arduino core manages its software/hardware watchdog internally.
  // Keep this function for compatibility with the original setup sequence.
  Serial.println(F("[WDT] ESP8266 core watchdog active; no ESP-IDF task WDT"));
}

// ============================================================
// 12. CENTRAL CHANNEL CONTROLLER
// ============================================================

void applyChannel(uint8_t ch, bool state,
                  bool publishMqtt) {

  if (ch >= RELAY_COUNT) return;

  if (channelState[ch] != state) {
    unsigned long now = millis();
    if (channelState[ch]) {
      totalOnSeconds[ch] += (uint32_t)((now - onStartedAt[ch]) / 1000UL);
      onStartedAt[ch] = 0;
    } else if (state) {
      onStartedAt[ch] = now;
    }
    channelState[ch] = state;
    digitalWrite(relayPins[ch], state ? RELAY_ON : RELAY_OFF);
  }

  Serial.print("[NOVIA] ");
  Serial.print(channelNames[ch]);
  Serial.print(" : ");
  Serial.println(state ? "ON" : "OFF");

  if (publishMqtt) mqttPublishRelayState();
}

// ============================================================
// 12. SYNCHRONIZE ALL CHANNELS
// ============================================================

void syncAllChannels() {
  mqttPublishRelayState();
  Serial.println(F("[NOVIA] ALL CHANNELS PUBLISHED TO MQTT"));
}

// ============================================================
// 13. PHYSICAL BUTTON HANDLER
// ============================================================

void handleButtons() {
  // Physical buttons are read through PCF8574, not direct ESP8266 GPIO.
  handleButtonsPCF8574();
}

