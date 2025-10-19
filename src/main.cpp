#include <WiFi.h>              // ou <ESP8266WiFi.h> se estiver usando um ESP8266
#include <PubSubClient.h>
#include <DHT.h>
#include <ArduinoJson.h>
#include "time.h"

// ---- CONFIGURAÇÕES DO SENSOR ----
#define DHTPIN 4               // Pino onde o DHT11 está conectado
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// ---- CONFIGURAÇÕES DE REDE ----
const char* ssid = "SUA_REDE_WIFI";
const char* password = "SUA_SENHA_WIFI";

// ---- CONFIGURAÇÕES DO BROKER MQTT ----
const char* mqtt_server = "broker.hivemq.com";
const int mqtt_port = 1883;
const char* topic = "emanuel/esp";

// ---- CLIENTES ----
WiFiClient espClient;
PubSubClient client(espClient);

// ---- CONFIGURAÇÃO DE TEMPO NTP ----
const char* ntpServer = "pool.ntp.org";
const long gmtOffset_sec = -10800; // GMT-3
const int daylightOffset_sec = 0;

void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("Conectando ao WiFi: ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi conectado!");
  Serial.print("Endereço IP: ");
  Serial.println(WiFi.localIP());
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Conectando ao broker MQTT...");
    if (client.connect("ESP32Client-Emanuel")) {
      Serial.println("Conectado!");
    } else {
      Serial.print("Falha, rc=");
      Serial.print(client.state());
      Serial.println(" Tentando novamente em 5 segundos");
      delay(5000);
    }
  }
}

String getTimeNow() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) {
    return "erro_obter_tempo";
  }
  char timeString[30];
  strftime(timeString, sizeof(timeString), "%Y-%m-%d %H:%M:%S", &timeinfo);
  return String(timeString);
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  
  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);

  // Inicializa o NTP
  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    Serial.println("Falha ao ler o DHT11!");
    delay(2000);
    return;
  }

  // Cria o JSON
  StaticJsonDocument<200> doc;
  doc["data_hora"] = getTimeNow();
  doc["temperatura"] = t;
  doc["umidade"] = h;

  char jsonBuffer[256];
  serializeJson(doc, jsonBuffer);

  // Publica no tópico
  client.publish(topic, jsonBuffer);
  
  Serial.print("Publicado no tópico ");
  Serial.print(topic);
  Serial.print(": ");
  Serial.println(jsonBuffer);

  delay(10000); // Envia a cada 10 segundos
}
