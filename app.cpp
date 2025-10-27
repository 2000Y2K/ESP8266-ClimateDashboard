// ESP8266.ino
// DHT22 on D4 (GPIO2), Soil sensor on A0
// CORS enabled, /data endpoint returns {"temp":..,"hum":..,"soil":..}
// Serial logs for debugging

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include "DHT.h"

#define DHTPIN 2        // D4 = GPIO2
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);
ESP8266WebServer server(80);

const char* ssid = "MERCUSYS_CONDE";
const char* password = "pedroconde";

// Calibration defaults (can ajustar si calibrás)
const int SOIL_MOIST_WET = 350;   // ADC value when soil is wet
const int SOIL_MOIST_DRY = 900;   // ADC value when soil is dry

float soilPercentFromADC(int adc) {
  // Map: 350 -> 100 (mojado), 900 -> 0 (seco)
  float p = 100.0 - ((float)(adc - SOIL_MOIST_WET) * 100.0 / (float)(SOIL_MOIST_DRY - SOIL_MOIST_WET));
  if (p < 0.0) p = 0.0;
  if (p > 100.0) p = 100.0;
  return p;
}

void sendCORSHeaders() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "GET,OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
}

void handleOptions() {
  sendCORSHeaders();
  server.send(200);
}

void handleData() {
  float t = dht.readTemperature();   // Celsius
  float h = dht.readHumidity();
  int soilRaw = analogRead(A0);
  float soil = soilPercentFromADC(soilRaw);

  // Always send CORS header
  server.sendHeader("Access-Control-Allow-Origin", "*");
  
  // Log
  Serial.print("[HTTP] /data requested -> ");
  Serial.print("Temp: "); Serial.print(t);
  Serial.print(" °C | Hum: "); Serial.print(h);
  Serial.print(" % | SoilRaw: "); Serial.print(soilRaw);
  Serial.print(" | Soil%: "); Serial.println(soil);

  if (isnan(t) || isnan(h)) {
    // If DHT fails, return 500 with an error field
    server.send(500, "application/json", "{\"error\":\"dht_nan\"}");
    return;
  }

  // Build JSON
  String json = "{";
  json += "\"temp\":" + String(t, 1) + ",";
  json += "\"hum\":" + String(h, 1) + ",";
  json += "\"soil\":" + String((int)round(soil));
  json += "}";

  server.send(200, "application/json", json);
}

void setup() {
  Serial.begin(115200);
  Serial.println();
  Serial.println("=== ESP8266 Iniciando ===");

  dht.begin();
  delay(2000); // permitir que DHT se estabilice

  WiFi.begin(ssid, password);
  Serial.print("Conectando a WiFi");
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    if (millis() - start > 20000) { // timeout 20s
      Serial.println();
      Serial.println("WiFi: timeout. Revisar credenciales.");
      break;
    }
  }
  Serial.println();
  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("WiFi conectado. IP: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("Continuando sin IP (modo degradado).");
  }

  // Handlers
  server.on("/data", HTTP_OPTIONS, handleOptions);
  server.on("/data", HTTP_GET, handleData);

  server.begin();
  Serial.println("Servidor HTTP iniciado en puerto 80");
}

void loop() {
  server.handleClient();
  // opcional: pequeña espera para no saturar la CPU
  delay(10);
}
