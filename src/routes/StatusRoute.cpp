#include "StatusRoute.h"
#include <ArduinoJson.h>
#include <WiFi.h>  

void setupStatusRoute(AsyncWebServer& server) {
  server.on("/status", HTTP_GET, [](AsyncWebServerRequest* request) {
    DynamicJsonDocument doc(512);

    // Basic status
    doc["status"] = "ok";
    doc["uptime_ms"] = millis();

    // STA info
    bool staConnected = (WiFi.status() == WL_CONNECTED);
    doc["sta"]["connected"] = staConnected;
    if (staConnected) {
      doc["sta"]["ip"] = WiFi.localIP().toString();
      doc["sta"]["ssid"] = WiFi.SSID();
      doc["sta"]["rssi"] = WiFi.RSSI();
    } else {
      doc["sta"]["ip"] = "";
      doc["sta"]["ssid"] = "";
      doc["sta"]["rssi"] = 0;
    }

    // AP info
    doc["ap"]["ip"] = WiFi.softAPIP().toString();
    doc["ap"]["ssid"] = WiFi.softAPSSID();
    doc["ap"]["clients"] = WiFi.softAPgetStationNum();

    String out;
    serializeJson(doc, out);
    request->send(200, "application/json", out);
  });
}
