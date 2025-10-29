#include <Arduino.h>
#include <WiFi.h>
#include <SPIFFS.h>
#include <ESPAsyncWebServer.h>

#include "routes/RootRoute.h"
#include "routes/StatusRoute.h"

// --- CONFIGURAÇÃO ---
// AP (ponto de acesso) — visível para conectar direto no ESP
const char* ap_ssid = "localhost2";
const char* ap_password = "12345678";

// STA (conectar a uma rede existente) — coloque suas credenciais aqui
// Se quiser, troque por "" para não tentar conectar como STA.
const char* sta_ssid = "localhost";
const char* sta_password = "127.0.0.1";

AsyncWebServer server(80);

void setup() {
  Serial.begin(115200);
  delay(100);

  // Monta SPIFFS
  if (!SPIFFS.begin(true)) {
    Serial.println("Erro ao montar SPIFFS!");
  } else {
    Serial.println("SPIFFS montado com sucesso.");
  }

  // Configure WiFi para AP + STA
  WiFi.mode(WIFI_MODE_APSTA);

  // 1) Inicia o Access Point
  bool apStarted = WiFi.softAP(ap_ssid, ap_password);
  if (apStarted) {
    Serial.println("Access Point criado com sucesso.");
    Serial.print("AP IP: ");
    Serial.println(WiFi.softAPIP());
  } else {
    Serial.println("Falha ao iniciar Access Point!");
  }

  // 2) Tenta conectar como STA (se ssid não estiver vazio)
  if (strlen(sta_ssid) > 0) {
    Serial.printf("Tentando conectar em STA: %s\n", sta_ssid);
    WiFi.begin(sta_ssid, sta_password);

    // Faz uma tentativa não-bloqueante com timeout simples (10s)
    unsigned long start = millis();
    const unsigned long timeout = 10000; // 10 segundos
    while (WiFi.status() != WL_CONNECTED && (millis() - start) < timeout) {
      delay(200);
      Serial.print(".");
    }
    Serial.println();

    if (WiFi.status() == WL_CONNECTED) {
      Serial.println("Conectado como STA!");
      Serial.print("STA IP: ");
      Serial.println(WiFi.localIP());
    } else {
      Serial.println("Não foi possível conectar em STA (timeout). Continuando com AP ativo.");
    }
  } else {
    Serial.println("Credenciais STA vazias — não será feita conexão como STA.");
  }

  // Registra rotas modulares
  setupRootRoute(server);
  setupStatusRoute(server);

  server.serveStatic("/", SPIFFS, "/");

  server.begin();
  Serial.println("Servidor web iniciado.");
}

void loop() {
  // seu código de monitoramento/sensores pode rodar aqui sem bloquear as rotas
}
