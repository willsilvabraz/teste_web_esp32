#include "RootRoute.h"
#include <SPIFFS.h>

void setupRootRoute(AsyncWebServer& server) {
  server.on("/", HTTP_GET, [](AsyncWebServerRequest* request) {
    request->send(SPIFFS, "/index.html", "text/html");
  });
}
