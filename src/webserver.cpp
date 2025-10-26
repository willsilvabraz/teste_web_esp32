#include "config.h"

WebServer server(SERVER_PORT);

void startServer() {
  server.begin();
  Serial.println("✅ WebServer iniciado na porta 80");
}
