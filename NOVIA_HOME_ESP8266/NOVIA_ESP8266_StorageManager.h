#pragma once

/*
  NOVIA HOME - ESP8266 Storage Manager
  Preferences/NVS-compatible subset backed by LittleFS.

  Supported API used by the original NOVIA source:
    begin(namespace, readOnly), end(), getString(), getBool(),
    getUInt(), getUShort(), putString(), putBool(), putUInt(),
    putUShort(), remove().

  File format: /novia.cfg
  Each record: key|type|value
  String values are hex-encoded so delimiters/newlines are safe.
*/

#include <Arduino.h>
#include <LittleFS.h>

class NoviaStorageManager {
public:
  bool begin(const char* nameSpace, bool readOnly = false) {
    (void)nameSpace; // Original firmware currently uses only namespace "novia".
    readOnlyMode = readOnly;

    if (!fsReady) {
      fsReady = LittleFS.begin();
      if (!fsReady) {
        Serial.println(F("[STORAGE] ERROR: LittleFS mount failed"));
        return false;
      }
    }

    if (!loaded) loadFile();
    sessionOpen = true;
    return true;
  }

  void end() {
    if (!sessionOpen) return;
    if (!readOnlyMode && dirty) saveFile();
    sessionOpen = false;
    readOnlyMode = true;
  }

  String getString(const char* key, const String& defaultValue = String()) {
    int i = findKey(key);
    return (i >= 0 && entries[i].type == 'S') ? entries[i].value : defaultValue;
  }

  bool getBool(const char* key, bool defaultValue = false) {
    int i = findKey(key);
    if (i < 0 || entries[i].type != 'B') return defaultValue;
    return entries[i].value == "1" || entries[i].value == "true";
  }

  uint32_t getUInt(const char* key, uint32_t defaultValue = 0) {
    int i = findKey(key);
    if (i < 0 || entries[i].type != 'U') return defaultValue;
    return (uint32_t)strtoul(entries[i].value.c_str(), nullptr, 10);
  }

  uint16_t getUShort(const char* key, uint16_t defaultValue = 0) {
    int i = findKey(key);
    if (i < 0 || entries[i].type != 'H') return defaultValue;
    return (uint16_t)strtoul(entries[i].value.c_str(), nullptr, 10);
  }

  size_t putString(const char* key, const String& value) {
    return setValue(key, 'S', value);
  }

  size_t putBool(const char* key, bool value) {
    return setValue(key, 'B', value ? "1" : "0");
  }

  size_t putUInt(const char* key, uint32_t value) {
    return setValue(key, 'U', String(value));
  }

  size_t putUShort(const char* key, uint16_t value) {
    return setValue(key, 'H', String(value));
  }

  bool remove(const char* key) {
    if (readOnlyMode) return false;
    int i = findKey(key);
    if (i < 0) return false;
    for (uint8_t j = (uint8_t)i; j + 1 < entryCount; ++j) entries[j] = entries[j + 1];
    --entryCount;
    dirty = true;
    return true;
  }

  bool isReady() const { return fsReady; }

private:
  struct Entry { String key; String value; char type = 0; };
  static const uint8_t MAX_ENTRIES = 48;
  static const char* filePath() { return "/novia.cfg"; }

  Entry entries[MAX_ENTRIES];
  uint8_t entryCount = 0;
  bool fsReady = false;
  bool loaded = false;
  bool dirty = false;
  bool sessionOpen = false;
  bool readOnlyMode = true;

  int findKey(const char* key) const {
    for (uint8_t i = 0; i < entryCount; ++i)
      if (entries[i].key == key) return i;
    return -1;
  }

  size_t setValue(const char* key, char type, const String& value) {
    if (!sessionOpen || !fsReady || readOnlyMode || !key || !*key) return 0;
    int i = findKey(key);
    if (i < 0) {
      if (entryCount >= MAX_ENTRIES) {
        Serial.println(F("[STORAGE] ERROR: entry limit reached"));
        return 0;
      }
      i = entryCount++;
      entries[i].key = key;
    }
    entries[i].type = type;
    entries[i].value = value;
    dirty = true;
    return value.length();
  }

  static String encodeHex(const String& input) {
    static const char hex[] = "0123456789ABCDEF";
    String out;
    out.reserve(input.length() * 2);
    for (size_t i = 0; i < input.length(); ++i) {
      uint8_t c = (uint8_t)input[i];
      out += hex[c >> 4];
      out += hex[c & 0x0F];
    }
    return out;
  }

  static String decodeHex(const String& input) {
    String out;
    out.reserve(input.length() / 2);
    for (size_t i = 0; i + 1 < input.length(); i += 2) {
      char pair[3] = { input[i], input[i + 1], 0 };
      out += (char)strtoul(pair, nullptr, 16);
    }
    return out;
  }

  void loadFile() {
    entryCount = 0;
    loaded = true;
    if (!LittleFS.exists(filePath())) return;

    File file = LittleFS.open(filePath(), "r");
    if (!file) {
      Serial.println(F("[STORAGE] WARNING: config file cannot be opened"));
      return;
    }

    while (file.available() && entryCount < MAX_ENTRIES) {
      String line = file.readStringUntil('\n');
      line.trim();
      int first = line.indexOf('|');
      int second = first < 0 ? -1 : line.indexOf('|', first + 1);
      if (first <= 0 || second != first + 2) continue;

      String key = line.substring(0, first);
      char type = line.charAt(first + 1);
      String raw = line.substring(second + 1);
      if (key.length() == 0) continue;

      entries[entryCount].key = key;
      entries[entryCount].type = type;
      entries[entryCount].value = (type == 'S') ? decodeHex(raw) : raw;
      ++entryCount;
    }
    file.close();
    Serial.printf("[STORAGE] Loaded %u records from LittleFS\n", entryCount);
  }

  bool saveFile() {
    File file = LittleFS.open(filePath(), "w");
    if (!file) {
      Serial.println(F("[STORAGE] ERROR: cannot write config file"));
      return false;
    }

    for (uint8_t i = 0; i < entryCount; ++i) {
      file.print(entries[i].key);
      file.print('|');
      file.print(entries[i].type);
      file.print('|');
      file.println(entries[i].type == 'S' ? encodeHex(entries[i].value) : entries[i].value);
    }
    file.flush();
    file.close();
    dirty = false;
    Serial.printf("[STORAGE] Saved %u records to LittleFS\n", entryCount);
    return true;
  }
};

