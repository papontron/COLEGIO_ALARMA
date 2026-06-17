#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <uri/UriBraces.h>
#include <ArduinoJson.h>
#define SSID "WIFI-JARA"
#define PASSWORD "JARA2020"
#define PIN_ALARMA 15
#define PIN_LED_WIFI 16

IPAddress local_IP(192, 168, 100, 90);
IPAddress gateway(192, 168, 100, 1);
IPAddress subnet(255, 255, 255, 0);
IPAddress primaryDNS(8, 8, 8, 8);
IPAddress secondaryDNS(8, 8, 4, 4);

WebServer server(3500);

void ConnectWifi() {
  Serial.begin(115200);
  Serial.println("Conectando a WiFi: " + String(SSID));
  
  WiFi.config(local_IP, gateway, subnet, primaryDNS, secondaryDNS);
  WiFi.begin(SSID, PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }
  
  Serial.println("\n✅ Conectado a WiFi");
  Serial.println("📍 IP: " + WiFi.localIP().toString());
  digitalWrite(PIN_LED_WIFI, HIGH);
}

void activarAlarma(int duracionMs) {
  Serial.println("🔔 Activando alarma por " + String(duracionMs) + " ms");
  digitalWrite(PIN_ALARMA, LOW);
  delay(duracionMs);
  digitalWrite(PIN_ALARMA, HIGH);
  Serial.println("🔇 Alarma apagada");
}

void InitWebServer() {
  // Endpoint con query parameters
  server.on("/alarma", HTTP_GET, []() {
    String uri = server.uri();
    Serial.println("URI recibida: " + uri);
    if (server.hasArg("duracion")) {
      int duracion = server.arg("duracion").toInt();
      activarAlarma(duracion);
      server.send(200, "text/plain", "OK: Alarma activada por " + String(duracion) + " ms");
    } else {
      server.send(400, "text/plain", "ERROR: Falta parámetro 'duracion'");
    }
  });
  
  // Endpoint con parámetros en ruta
  server.on(UriBraces("/alarma/{}/{}"), []() {
    String tipo = server.pathArg(0);
    int duracion = server.pathArg(1).toInt();
    activarAlarma(duracion);
    JsonDocument doc;
    doc["tipo"] = tipo;
    doc["duracion"] = duracion;
    String response;
    serializeJson(doc, response);
    Serial.println("params: " + response);
    server.send(200, "application/json", response);
  });
  server.on("/alarma", HTTP_POST, []() {
    if(server.hasArg("plain")){
      String body = server.arg("plain");
      server.send(200, "text/plain", body);
      return;
      JsonDocument doc;
      DeserializationError error = deserializeJson(doc, body);
      if(error){
        server.send(401,"text/plain", "Error, invalid data");
        return;
      }
      if(!doc["duracion"].is<int>()|| !doc["nombre"].is<String>()){
        server.send(400, "text/plain", "Error, falta duracion o nombre");
        return;
      }
      int duracion = doc["duracion"];
      String nombre = doc["nombre"];
      JsonDocument response;
      response["nombre"] = nombre;
      response["duracion"] = duracion;
      String stringResponse;
      serializeJson(response, stringResponse);
      server.send(200, "application/json", stringResponse);
      return;
    }
    server.send(400, "text/plain", "error, no body is preset");

    // String body = server.arg("data");
    // Serial.println("Body recibido: " + body);
    // JsonDocument doc;
    // DeserializationError error = deserializeJson(doc, body);
    // if (error) {
    //   Serial.println("Error al parsear JSON: " + String(error.c_str()));
    //   server.send(400, "text/plain", "ERROR: JSON inválido");
    //   return;
    // }
    // if (!doc.containsKey("duracion")) {
    //   server.send(400, "text/plain", "ERROR: Falta campo 'duracion'");
    //   return;
    // }
    // int duracion = doc["duracion"];
    // activarAlarma(duracion);
    // server.send(200, "text/plain", "OK: Alarma activada por " + String(duracion) + " ms");
  });
  // Endpoint de estado
  server.on("/status", []() {
    String estado = "online";
    server.send(200, "text/plain", estado);
  });
  server.on("*", HTTP_GET, []() {
    String uri = server.uri();
    Serial.println("URI no encontrada: " + uri);
    server.send(404, "text/plain", "ERROR: Endpoint no encontrado");
  });
  server.begin();
  Serial.println("🌐 Servidor web iniciado en puerto 3500");
}

void setup() {
  pinMode(PIN_ALARMA, OUTPUT);
  pinMode(PIN_LED_WIFI, OUTPUT);
  digitalWrite(PIN_ALARMA, HIGH);
  digitalWrite(PIN_LED_WIFI, LOW);
  ConnectWifi();
  InitWebServer();
}

void loop() {
  server.handleClient();
}
