#pragma once
#include "NOVIA_EMQX_CA.h"

static BearSSL::WiFiClientSecure mqttTlsClient;
static PubSubClient mqttClient(mqttTlsClient);
static BearSSL::X509List mqttTrustAnchor(EMQX_CA_CERT);
static char mqttClientId[48];
static char mqttTopicCmd[80];
static char mqttTopicRelay[80];
static char mqttTopicStatus[80];
static char mqttTopicAutomation[80];
static char mqttTopicAck[80];
static unsigned long mqttLastPublish = 0;

void mqttPublishRelayState() {
  if (!mqttClient.connected()) return;
  StaticJsonDocument<256> doc;
  static const char *keys[4] = {"ch1","ch2","ch3","ch4"};
  for (uint8_t i=0;i<4;i++) doc[keys[i]] = channelState[i] ? 1 : 0;
  doc["device"] = mqttDeviceId;
  doc["uptime"] = millis()/1000UL;
  char payload[256]; size_t n=serializeJson(doc,payload,sizeof(payload));
  mqttClient.publish(mqttTopicRelay,reinterpret_cast<const uint8_t*>(payload),static_cast<unsigned int>(n),true);
}

void mqttPublishStatus(bool online) {
  if (!mqttClient.connected()) return;
  StaticJsonDocument<192> doc;
  doc["online"] = online; doc["device"] = mqttDeviceId;
  doc["ip"] = WiFi.status()==WL_CONNECTED ? WiFi.localIP().toString() : WiFi.softAPIP().toString();
  doc["rssi"] = WiFi.status()==WL_CONNECTED ? WiFi.RSSI() : 0;
  char payload[192]; size_t n=serializeJson(doc,payload,sizeof(payload));
  mqttClient.publish(mqttTopicStatus,reinterpret_cast<const uint8_t*>(payload),static_cast<unsigned int>(n),true);
}

void mqttPublishAutomation() {
  if (!mqttClient.connected()) return;
  StaticJsonDocument<512> doc;
  doc["device"] = mqttDeviceId;
  JsonArray channels = doc.createNestedArray("channels");
  for (uint8_t i=0;i<4;i++) {
    JsonObject c=channels.createNestedObject(); c["channel"]=i+1;
    c["timerActive"] = timerDeadline[i] != 0;
    c["timerTarget"] = timerTarget[i];
    c["timerPaused"] = timerPausedRemainingMs[i] > 0;
    c["remainingMs"] = timerPausedRemainingMs[i] ? timerPausedRemainingMs[i] : (timerDeadline[i] && (long)(timerDeadline[i]-millis())>0 ? timerDeadline[i]-millis() : 0);
    c["scheduleEnabled"] = scheduleEnabled[i]; c["scheduleOn"] = scheduleOnMinute[i]; c["scheduleOff"] = scheduleOffMinute[i]; c["windowActive"] = false;
  }
  char payload[512]; size_t n=serializeJson(doc,payload,sizeof(payload));
  mqttClient.publish(mqttTopicAutomation,reinterpret_cast<const uint8_t*>(payload),static_cast<unsigned int>(n),true);
}

void mqttAck(const char *requestId, bool ok, const char *message) {
  if (!mqttClient.connected()) return;
  StaticJsonDocument<192> doc; if(requestId && *requestId) doc["requestId"]=requestId;
  doc["ok"]=ok; doc["message"]=message; doc["device"]=mqttDeviceId;
  char payload[192]; size_t n=serializeJson(doc,payload,sizeof(payload)); mqttClient.publish(mqttTopicAck,reinterpret_cast<const uint8_t*>(payload),static_cast<unsigned int>(n),false);
}

void mqttCallback(char *topic, byte *payload, unsigned int length) {
  StaticJsonDocument<768> doc;
  DeserializationError err=deserializeJson(doc,payload,length);
  if(err) { mqttAck("",false,"invalid_json"); return; }
  const char *rid=doc["requestId"] | "";
  String t(topic); bool ok=false; const char *message="unsupported_command";
  if(t.endsWith("/relay")) {
    if(doc.containsKey("channel") && doc.containsKey("state")) {
      int ch=doc["channel"] | 0; if(ch>=1 && ch<=4) { applyChannel(ch-1,doc["state"].as<bool>(),false); ok=true; message="relay_updated"; }
    } else {
      for(uint8_t i=0;i<4;i++) { char key[5]; snprintf(key,sizeof(key),"ch%u",i+1); if(doc.containsKey(key)) applyChannel(i,doc[key].as<int>()!=0,false); }
      ok=true; message="relay_updated";
    }
    mqttPublishRelayState();
  } else if(t.endsWith("/sync")) { mqttPublishRelayState(); mqttPublishAutomation(); mqttPublishStatus(true); ok=true; message="synced"; }
  else if(t.endsWith("/timer")) {
    int ch=doc["channel"] | 0; const char *action=doc["action"] | "start";
    if(ch>=1 && ch<=4) { uint8_t i=ch-1;
      if(!strcmp(action,"cancel")) { timerDeadline[i]=0; timerPausedRemainingMs[i]=0; savePersistentTimer(i,0,0); ok=true; }
      else if(!strcmp(action,"start") && (doc["target"].is<bool>() || doc["target"].is<int>())) {
        uint32_t ms=doc["durationMs"] | 0UL; int target=doc["target"].is<bool>()?(doc["target"].as<bool>()?1:0):doc["target"].as<int>();
        if(ms>0 && ms<=604800000UL && (target==0 || target==1)) { timerTarget[i]=target==1; timerPausedRemainingMs[i]=0; timerDeadline[i]=millis()+ms; savePersistentTimer(i,(ms+999)/1000,0); ok=true; }
      } else if(!strcmp(action,"pause") && timerDeadline[i] && (long)(timerDeadline[i]-millis())>0) {
        timerPausedRemainingMs[i]=timerDeadline[i]-millis(); timerDeadline[i]=0; ok=true;
      } else if(!strcmp(action,"resume") && timerPausedRemainingMs[i]) {
        timerDeadline[i]=millis()+timerPausedRemainingMs[i]; timerPausedRemainingMs[i]=0; ok=true;
      }
      message=ok?"timer_updated":"invalid_timer"; mqttPublishAutomation();
    }
  } else if(t.endsWith("/schedule")) {
    int ch=doc["channel"] | 0; if(ch>=1 && ch<=4) { uint8_t i=ch-1; int on=doc["onMinute"]|0, off=doc["offMinute"]|0;
      if(on>=0 && on<1440 && off>=0 && off<1440 && on!=off) { scheduleEnabled[i]=doc["enabled"]|false; scheduleOnMinute[i]=on; scheduleOffMinute[i]=off; autoMode=true; saveAutomationConfig(); ok=true; }
      message=ok?"schedule_updated":"invalid_schedule"; mqttPublishAutomation();
    }
  }
  mqttAck(rid,ok,message);
}

void mqttDisconnect() { if(mqttClient.connected()) mqttClient.disconnect(); }

void mqttBegin() {
  mqttTlsClient.setTrustAnchors(&mqttTrustAnchor);
  mqttTlsClient.setTimeout(3);
  mqttClient.setServer(mqttHost.c_str(),mqttPort);
  mqttClient.setCallback(mqttCallback);
  mqttClient.setBufferSize(768);
  mqttClient.setKeepAlive(30);
  mqttClient.setSocketTimeout(3);
  snprintf(mqttClientId,sizeof(mqttClientId),"novia-%s-%06X",mqttDeviceId.c_str(),ESP.getChipId() & 0xFFFFFF);
  snprintf(mqttTopicCmd,sizeof(mqttTopicCmd),"novia/%s/cmd/#",mqttDeviceId.c_str());
  snprintf(mqttTopicRelay,sizeof(mqttTopicRelay),"novia/%s/state/relay",mqttDeviceId.c_str());
  snprintf(mqttTopicStatus,sizeof(mqttTopicStatus),"novia/%s/state/status",mqttDeviceId.c_str());
  snprintf(mqttTopicAutomation,sizeof(mqttTopicAutomation),"novia/%s/state/automation",mqttDeviceId.c_str());
  snprintf(mqttTopicAck,sizeof(mqttTopicAck),"novia/%s/state/ack",mqttDeviceId.c_str());
}

void handleMqtt() {
  if(WiFi.status()!=WL_CONNECTED || !mqttConfigured) return;
  if(mqttClient.connected()) {
    mqttClient.loop();
    if((uint32_t)(millis()-mqttLastPublish)>=60000UL) { mqttLastPublish=millis(); mqttPublishRelayState(); mqttPublishAutomation(); }
    return;
  }
  if((uint32_t)(millis()-lastMqttAttempt)<mqttRetryInterval) return;
  lastMqttAttempt=millis();
  if(mqttClient.connect(mqttClientId,mqttUser.c_str(),mqttPass.c_str(),mqttTopicStatus,1,true,"{\"online\":false,\"device\":\"esp2\"}")) {
    mqttClient.subscribe(mqttTopicCmd); mqttRetryExponent=0; mqttRetryInterval=MQTT_RETRY_BASE_MS;
    mqttPublishStatus(true); mqttPublishRelayState(); mqttPublishAutomation();
    Serial.println(F("[MQTT] EMQX TLS CONNECTED; subscribed cmd/#"));
  } else {
    if(mqttRetryExponent<5) mqttRetryExponent++;
    mqttRetryInterval=MQTT_RETRY_BASE_MS << mqttRetryExponent;
    if(mqttRetryInterval>MQTT_RETRY_MAX_MS) mqttRetryInterval=MQTT_RETRY_MAX_MS;
    Serial.printf("[MQTT] connect failed rc=%d retry=%lu ms\n",mqttClient.state(),mqttRetryInterval);
  }
}
