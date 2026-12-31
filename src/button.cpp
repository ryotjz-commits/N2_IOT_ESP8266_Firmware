#include "button.h"
#include <Wire.h>
#include "config.h"
#include "relay.h"
Button button;

namespace { bool pcfWrite(uint8_t value) { Wire.beginTransmission(PCF8574_ADDRESS); Wire.write(value); return Wire.endTransmission()==0; }
uint8_t pcfRead() { Wire.requestFrom((int)PCF8574_ADDRESS,1); return Wire.available() ? (uint8_t)Wire.read() : 0xFF; } }

void Button::begin() {
  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
  Wire.setClock(100000);
  if (!pcfWrite(0xFF)) Serial.println(F("[BUTTON] PCF8574 tidak terdeteksi pada alamat 0x20."));
  uint8_t value=pcfRead();
  for(uint8_t i=0;i<4;i++){ raw[i]=stable[i]=((value>>i)&1); changed[i]=millis(); }
}
void Button::update() {
  const uint32_t now=millis();
  pcfWrite(0xFF); // PCF8574 quasi-bidirectional pins dilepas HIGH untuk input.
  const uint8_t value=pcfRead();
  for(uint8_t i=0;i<4;i++) {
    bool v=(value>>i)&1;
    if(v!=raw[i]) { raw[i]=v; changed[i]=now; }
    if((uint32_t)(now-changed[i])>=BUTTON_DEBOUNCE_MS && stable[i]!=raw[i]) {
      stable[i]=raw[i]; if(stable[i]==LOW) relay.setRelay(i,!relay.getRelay(i),SRC_BUTTON);
    }
  }
}
