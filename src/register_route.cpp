#include "config.h"

void handleRegister() {
  if (server.method() == HTTP_POST) {
    String nome = server.arg("nome");
    String idade = server.arg("idade");

    Serial.printf("👤 Pessoa registrada: %s (%s anos)\n", nome.c_str(), idade.c_str());
    server.send(200, "text/plain", "Pessoa registrada com sucesso!");
  } else {
    server.send(405, "text/plain", "Método não permitido");
  }
}

void registerRoutes() {
  server.on("/registrar", HTTP_POST, handleRegister);
}
