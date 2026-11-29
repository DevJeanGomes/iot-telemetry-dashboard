#include <WiFi.h>
#include <HTTPClient.h>

const char* ssid = "SUA_REDE_WIFI";
const char* password = "SUA_SENHA_WIFI";
const char* serverUrl = "http://192.168.1.100:5000/api/telemetria";

const int TRIG_PIN = 5;
const int ECHO_PIN = 18;

void setup() {
Serial.begin(115200);
pinMode(TRIG_PIN, OUTPUT);
pinMode(ECHO_PIN, INPUT);

WiFi.begin(ssid, password);
while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
}
Serial.println("\nWiFi Conectado!");
}

float medirDistanciaCM() {
digitalWrite(TRIG_PIN, LOW);
delayMicroseconds(2);
digitalWrite(TRIG_PIN, HIGH);
delayMicroseconds(10);
digitalWrite(TRIG_PIN, LOW);
long duracao = pulseIn(ECHO_PIN, HIGH);
  return duracao * 0.034 / 2;
}

void loop() {
if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(serverUrl);
    http.addHeader("Content-Type", "application/json");

    float distancia = medirDistanciaCM();
    String statusPorta = (distancia < 15.0) ? "FECHADO" : "ABERTO";

    String payload = "{\"dispositivo\":\"ESP32-Portao\",\"distancia_cm\":" + String(distancia, 1) + ",\"status\":\"" + statusPorta + "\"}";
    int httpCode = http.POST(payload);

    Serial.println("Enviado: " + payload + " | HTTP: " + String(httpCode));
    http.end();
}
delay(3000);
}