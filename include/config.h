#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

// Defina sua rede Wi-Fi
#define WIFI_SSID "localhost"
#define WIFI_PASSWORD "127.0.0.1"

// Porta do servidor
#define SERVER_PORT 80

extern WebServer server;

#endif
