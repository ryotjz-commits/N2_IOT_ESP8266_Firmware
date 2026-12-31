#include "activity_log.h"
#include "storage.h"
#include <time.h>
#include "time_manager.h"
#include "wifi_manager.h"

ActivityLogN2 activityLog;
static String jsonEscape(const String& input) {
  String out; out.reserve(input.length()+8);
  for(size_t i=0;i<input.length();i++){ char c=input[i]; if(c=='"'||c=='\\'){out+='\\';out+=c;} else if(c=='\n')out+="\\n"; else if(c=='\r')out+="\\r"; else if((uint8_t)c>=0x20)out+=c; }
  return out;
}
static String safeField(String value){value.replace(";",",");value.replace("\n"," ");value.replace("\r"," ");if(value.length()>72)value.remove(72);return value;}
void ActivityLogN2::begin(){
  nextIndex=(uint8_t)(storage.getString("evt_next","0").toInt()%MAX_EVENTS);
  storedCount=(uint8_t)storage.getString("evt_count","0").toInt(); if(storedCount>MAX_EVENTS)storedCount=MAX_EVENTS;
  initialized=true; add("SYSTEM","N2 IOT ESP8266 mulai; riwayat sebelumnya dipertahankan");
}
void ActivityLogN2::add(const char* category,const String& message){
  if(!initialized)return;
  String record=String((uint32_t)timeManager.epoch())+";"+String(millis()/1000UL)+";"+(category?category:"SYSTEM")+";"+safeField(message);
  storage.putString((String("evt_e")+nextIndex).c_str(),record);
  nextIndex=(uint8_t)((nextIndex+1)%MAX_EVENTS);if(storedCount<MAX_EVENTS)++storedCount;
  storage.putString("evt_next",String(nextIndex));storage.putString("evt_count",String(storedCount));
}
void ActivityLogN2::update(){
  if(!initialized)return;bool wifiNow=wifiManager.connected(),timeNow=timeManager.isValid();
  if(wifiNow!=lastWifi){add("NETWORK",wifiNow?"Wi-Fi tersambung":"Wi-Fi terputus");lastWifi=wifiNow;}
  if(timeNow&&!lastTimeValid)add("TIME","Waktu ESP8266 valid setelah sinkronisasi");lastTimeValid=timeNow;
}
String ActivityLogN2::toJson(uint8_t limit){
  if(!limit||limit>MAX_EVENTS)limit=MAX_EVENTS;String json;json.reserve(2800);
  json="{\"count\":"+String(storedCount)+",\"events\":[";uint8_t available=storedCount<limit?storedCount:limit;
  for(uint8_t n=0;n<available;n++){
    uint8_t index=(uint8_t)((nextIndex+MAX_EVENTS-1-n)%MAX_EVENTS);String record=storage.getString((String("evt_e")+index).c_str(),"");if(!record.length())continue;
    int p1=record.indexOf(';'),p2=record.indexOf(';',p1+1),p3=record.indexOf(';',p2+1);if(p1<0||p2<0||p3<0)continue;
    uint32_t epoch=(uint32_t)record.substring(0,p1).toInt(),uptime=(uint32_t)record.substring(p1+1,p2).toInt();
    String category=record.substring(p2+1,p3),message=record.substring(p3+1);if(json[json.length()-1]!='[')json+=',';
    json+="{\"epoch\":"+String(epoch)+",\"uptimeSeconds\":"+String(uptime)+",\"category\":\""+jsonEscape(category)+"\",\"message\":\""+jsonEscape(message)+"\"}";
  }
  json+="]}";return json;
}
void ActivityLogN2::clear(){
  if(!initialized)return;for(uint8_t i=0;i<MAX_EVENTS;i++)storage.putString((String("evt_e")+i).c_str(),"");
  nextIndex=0;storedCount=0;storage.putString("evt_next","0");storage.putString("evt_count","0");add("SYSTEM","Riwayat aktivitas dibersihkan");
}
