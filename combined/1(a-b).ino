#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <DHT.h>

const char* ssid = "SSID";
const char* password = "PASSWORD";

#define DHTPIN D4
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

ESP8266WebServer server(80);

void handleRoot() {

  float temp = dht.readTemperature();
  float hum = dht.readHumidity();

  String msg = "Temp: " + String(temp);
  msg += "\nHumidity: " + String(hum);

  server.send(200,"text/plain",msg);
}

void setup() {

  Serial.begin(115200);

  dht.begin();

  WiFi.begin(ssid,password);

  while(WiFi.status()!=WL_CONNECTED){
    delay(500);
  }

  Serial.println(WiFi.localIP());

  server.on("/",handleRoot);

  server.begin();
}

void loop() {
  server.handleClient();
}

// For Exp B add the below at the end
// server.on("/stats",handleStats);
// void handleStats() {
// server.send(200,"text/plain",
// "Heap:"+String(ESP.getFreeHeap())+
// "\nCPU:"+String(ESP.getCpuFreqMHz()));
// }
