#include "storage.h"
Storage storage;

String Storage::pathFor(const char* key) const {
  String p = "/kv/";
  for (const char* c = key; *c; ++c) {
    const char v = *c;
    if ((v >= 'a' && v <= 'z') || (v >= 'A' && v <= 'Z') || (v >= '0' && v <= '9') || v == '_') p += v;
  }
  p += ".txt";
  return p;
}

void Storage::begin() {
  ready = LittleFS.begin();
  if (!ready) {
    Serial.println(F("[FS] LittleFS gagal dipasang; format otomatis tidak dilakukan demi keamanan data."));
    return;
  }
  if (!LittleFS.exists("/kv")) LittleFS.mkdir("/kv");
  for (uint8_t i=0;i<4;i++) relayState[i] = getBool((String("r")+i).c_str(), false);
  Serial.println(F("[FS] LittleFS siap."));
}

bool Storage::getRelay(uint8_t ch) const { return ch < 4 ? relayState[ch] : false; }
void Storage::setRelay(uint8_t ch, bool state) {
  if (ch >= 4) return;
  relayState[ch] = state;
  putBool((String("r")+ch).c_str(), state);
}
String Storage::getString(const char* key, const String& fallback) {
  if (!ready) return fallback;
  File f = LittleFS.open(pathFor(key), "r");
  if (!f) return fallback;
  String v = f.readString(); f.close(); return v;
}
void Storage::putString(const char* key, const String& value) {
  if (!ready) return;
  File f = LittleFS.open(pathFor(key), "w");
  if (!f) { Serial.printf("[FS] Gagal menulis key %s\n", key); return; }
  f.print(value); f.close();
}
bool Storage::getBool(const char* key, bool fallback) {
  String v = getString(key, fallback ? "1" : "0"); return v == "1" || v == "true";
}
void Storage::putBool(const char* key, bool value) { putString(key, value ? "1" : "0"); }
ChannelSchedule Storage::getSchedule(uint8_t ch) {
  ChannelSchedule s; if (ch>=4 || !ready) return s;
  s.enabled=getBool((String("se")+ch).c_str(),false);
  s.onMinute=(uint16_t)getString((String("son")+ch).c_str(),"0").toInt();
  s.offMinute=(uint16_t)getString((String("sof")+ch).c_str(),"0").toInt(); return s;
}
void Storage::setSchedule(uint8_t ch,const ChannelSchedule& s) {
  if(ch>=4||!ready)return;
  putBool((String("se")+ch).c_str(),s.enabled);
  putString((String("son")+ch).c_str(),String(s.onMinute));
  putString((String("sof")+ch).c_str(),String(s.offMinute));
}
ChannelTimer Storage::getTimer(uint8_t ch) {
  ChannelTimer t; if(ch>=4||!ready)return t;
  t.active=getBool((String("ta")+ch).c_str(),false);
  t.target=getBool((String("tt")+ch).c_str(),false);
  t.remainingMs=(uint32_t)getString((String("tr")+ch).c_str(),"0").toInt(); return t;
}
void Storage::setTimer(uint8_t ch,const ChannelTimer& t) {
  if(ch>=4||!ready)return;
  putBool((String("ta")+ch).c_str(),t.active);
  putBool((String("tt")+ch).c_str(),t.target);
  putString((String("tr")+ch).c_str(),String(t.remainingMs));
}
void Storage::clearAll() {
  if (ready) {
    Dir dir = LittleFS.openDir("/kv");
    while (dir.next()) LittleFS.remove(dir.fileName());
  }
  for (uint8_t i=0;i<4;i++) relayState[i]=false;
}
