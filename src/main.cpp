#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>
#include <ArduinoJson.h>
#include "time.h"
#include "FS.h"
#include "SPIFFS.h"
#include <WebServer.h>

// ---- CONFIGURAÇÕES DO SENSOR ----
#define DHTPIN 4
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
WebServer server(80);

// ---- CONFIGURAÇÃO DE TEMPO NTP ----
const char* ntpServer = "pool.ntp.org";
const long gmtOffset_sec = -10800; // GMT-3
const int daylightOffset_sec = 0;

void setup_wifi() {
  Serial.println();
  Serial.print("Conectando ao WiFi: ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi conectado!");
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

// Função para salvar leitura em CSV
void salvarCSV(String dataHora, float temp, float umi) {
  File file = SPIFFS.open("/leituras.csv", FILE_APPEND);
  if (!file) {
    Serial.println("Erro ao abrir o arquivo CSV!");
    return;
  }

  file.printf("%s,%.2f,%.2f\n", dataHora.c_str(), temp, umi);
  file.close();

  Serial.println("Leitura salva no CSV com sucesso!");
}

// Endpoint: Baixar arquivo CSV
void handleDownload() {
  if (!SPIFFS.exists("/leituras.csv")) {
    server.send(404, "text/plain", "Arquivo CSV não encontrado.");
    return;
  }

  File file = SPIFFS.open("/leituras.csv", FILE_READ);
  if (!file) {
    server.send(500, "text/plain", "Erro ao abrir o arquivo CSV.");
    return;
  }

  server.streamFile(file, "text/csv");
  file.close();
}

// Endpoint: Excluir arquivo CSV
void handleDelete() {
  if (!SPIFFS.exists("/leituras.csv")) {
    server.send(404, "text/plain", "Arquivo CSV não existe.");
    return;
  }

  if (SPIFFS.remove("/leituras.csv")) {
    server.send(200, "text/plain", "Arquivo CSV excluído com sucesso!");
    Serial.println("Arquivo CSV removido manualmente pelo usuário.");
    
    // Recria o arquivo vazio com cabeçalho
    File file = SPIFFS.open("/leituras.csv", FILE_WRITE);
    if (file) {
      file.println("data_hora,temperatura,umidade");
      file.close();
    }
  } else {
    server.send(500, "text/plain", "Falha ao excluir o arquivo CSV.");
  }
}

// Endpoint: Página inicial informativa
void handleRoot() {
  String html = "<html><body style='font-family:sans-serif;text-align:center;margin-top:40px'>";
  html += "<h2>Servidor ESP32 - Leituras DHT11</h2>";
  html += "<p><a href=\"/download\">📥 Baixar arquivo CSV</a></p>";
  html += "<p><a href=\"/delete\" onclick=\"return confirm('Deseja realmente excluir o arquivo CSV?')\">🗑️ Excluir arquivo CSV</a></p>";
  html += "<hr><small>IP do ESP: " + WiFi.localIP().toString() + "</small></body></html>";
  server.send(200, "text/html", html);
}

void setup() {
  Serial.begin(115200);
  dht.begin();

  // Inicia SPIFFS
  if (!SPIFFS.begin(true)) {
    Serial.println("Erro ao montar SPIFFS!");
    return;
  }

  // Cria o arquivo CSV com cabeçalho, se não existir
  if (!SPIFFS.exists("/leituras.csv")) {
    File file = SPIFFS.open("/leituras.csv", FILE_WRITE);
    if (file) {
      file.println("data_hora,temperatura,umidade");
      file.close();
    }
  }

  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);
  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);

  // ---- CONFIGURA SERVIDOR HTTP ----
  server.on("/", handleRoot);
  server.on("/download", handleDownload);
  server.on("/delete", handleDelete);
  server.begin();
  Serial.println("Servidor HTTP iniciado!");
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();
  server.handleClient();

  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    Serial.println("Falha ao ler o DHT11!");
    delay(2000);
    return;
  }

  String agora = getTimeNow();

  // Envia via MQTT
  StaticJsonDocument<200> doc;
  doc["data_hora"] = agora;
  doc["temperatura"] = t;
  doc["umidade"] = h;

  char jsonBuffer[256];
  serializeJson(doc, jsonBuffer);
  client.publish(topic, jsonBuffer);

  // Mostra no monitor
  Serial.print("Publicado no tópico ");
  Serial.print(topic);
  Serial.print(": ");
  Serial.println(jsonBuffer);

  // Salva localmente no CSV
  salvarCSV(agora, t, h);

  delay(10000); // A cada 10 segundos
}
