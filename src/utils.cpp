// #include "utils.h"
// #include <uri/UriBraces.h>
// #include <ArduinoJson.h>

// void ConnectWifi(String ssid, String password){
//     WiFi.begin(ssid, password);
//     while(WiFi.status() != WL_CONNECTED){
//         delay(500);
//         Serial.print(".");
//     }
//     Serial.println("\n✅ Conectado a WiFi");
//     Serial.println("📍 IP: " + WiFi.localIP().toString());
    
// }

// void InitWebServer(WebServer &server) {
//   // Endpoint con query parameters
//   server.on("/alarma", HTTP_GET, [&server]() {
//     String uri = server.uri();
//     Serial.println("URI recibida: " + uri);
//     if (server.hasArg("duracion")) {
//       int duracion = server.arg("duracion").toInt();
//       server.send(200, "text/plain", "OK: Alarma activada por " + String(duracion) + " ms");
//     } else {
//       server.send(400, "text/plain", "ERROR: Falta parámetro 'duracion'");
//     }
//   });
  
//   // Endpoint con parámetros en ruta
//   server.on(UriBraces("/alarma/{}"), [&server]() {
//     String tipo = server.pathArg(0);
//     int duracion = server.pathArg(1).toInt();
//     JsonDocument doc;
//     doc["tipo"] = tipo;
//     doc["duracion"] = duracion;
//     String response;
//     serializeJson(doc, response);
//     Serial.println("params: " + response);
//     server.send(200, "application/json", response);
//   });
  
//   // Endpoint de estado
//   server.on("/status", [&server]() {
//     String estado = "online";
//     server.send(200, "text/plain", estado);
//   });
// }