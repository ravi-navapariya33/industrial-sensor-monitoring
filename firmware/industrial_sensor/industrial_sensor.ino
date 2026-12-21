#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>
#include <time.h>
#include "config.h"
DHT dht(4,DHT22);
WiFiClient network;
PubSubClient mqtt(network);
void setup() {
  Serial.begin(115200); dht.begin(); WiFi.mode(WIFI_STA); WiFi.begin(WIFI_SSID,WIFI_PASSWORD);
  mqtt.setServer(MQTT_HOST,1883); configTime(0,0,"pool.ntp.org");
}
void loop() {
  if(WiFi.status()!=WL_CONNECTED){delay(1000);return;}
  if(!mqtt.connected()) {if(!mqtt.connect("esp32-motor-01")){delay(2000);return;}}
  mqtt.loop();
  static unsigned long last=0;
  if(millis()-last<5000) return;
  last=millis(); float t=dht.readTemperature(), h=dht.readHumidity();
  if(isnan(t)||isnan(h)) {Serial.println("Sensor read failed");return;}
  struct tm tmNow; char ts[32]="";
  if(getLocalTime(&tmNow,100)) strftime(ts,sizeof(ts),"%Y-%m-%dT%H:%M:%SZ",&tmNow);
  char payload[220]; snprintf(payload,sizeof(payload),"{\"device_id\":\"motor-01\",\"temperature_c\":%.2f,\"humidity_pct\":%.2f,\"timestamp\":\"%s\"}",t,h,ts);
  if(!mqtt.publish("factory/motor-01/telemetry",payload)) Serial.println("Publish failed");
}
