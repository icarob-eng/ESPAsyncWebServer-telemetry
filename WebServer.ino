#include <Arduino.h>
#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include <Adafruit_BMP085.h>  // biblioteca que suporta o bmp180
#include "consts.h"

#define LED_PIN 2

bool ledState = false;

AsyncWebServer server(80);
Adafruit_BMP085 bmp;

// entrega página html
void handleRoot(AsyncWebServerRequest *request) {
  request->send_P(200, "text/html", index_html);
}

// retorna leitura de telemetria
void handleValue(AsyncWebServerRequest *request) {
  float altitude = bmp.readAltitude();
  request->send(200, "text/plain", String(altitude, 2));
}

// executa mudança de estado do LED
void handleToggle(AsyncWebServerRequest *request) {
  ledState = !ledState;
  digitalWrite(LED_PIN, ledState);
  request->send(200, "text/plain", ledState ? "ON" : "OFF");
}

void setup() {
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  
  Serial.print("Conectando à rede ");
  Serial.print(ssid);
  
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(" ");
  Serial.println("Conectado com sucesso.");
  Serial.print("Endereço de IP: ");
  Serial.print(WiFi.localIP());

  
  if (!bmp.begin()) {
    Serial.println("BMP não encontrado.");

    while (true) delay(100);
  }
  
  server.on("/",       HTTP_GET, handleRoot);
  server.on("/value",  HTTP_GET, handleValue);
  server.on("/toggle", HTTP_GET, handleToggle);

  server.begin();
}

void loop() {
  // estou tão sozinho :(
}
