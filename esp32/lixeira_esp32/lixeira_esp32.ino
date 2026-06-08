#include <WiFi.h>
#include <WebServer.h>
#include <ESP32Servo.h>
#include <SPIFFS.h>

// === WiFi CONFIG ===
const char* AP_SSID = "Lixeira_IA";
const char* AP_PASS = "lixeira123";

// === SERVO CONFIG ===
// Trocar os angulos aqui ao mudar o modelo de IA
const int SERVO_PIN = 13;  // GPIO 13 - pino seguro para servo no ESP32 (GPIO 9 era Arduino)
const int POS_CMD1  = 0;   // cmd 1 -> "direita"  -> fechado
const int POS_CMD2  = 90;  // cmd 2 -> "acima"    -> meio aberto
const int POS_CMD3  = 180; // cmd 3 -> "esquerda" -> aberto

Servo servo;
WebServer server(80);

void addCORSHeaders() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "GET, OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
}

String getContentType(String filename) {
  if (filename.endsWith(".html")) return "text/html; charset=utf-8";
  if (filename.endsWith(".js"))   return "application/javascript";
  if (filename.endsWith(".json")) return "application/json";
  return "application/octet-stream";
}

bool serveFile(String path) {
  if (!SPIFFS.exists(path)) return false;
  File f = SPIFFS.open(path, "r");
  server.streamFile(f, getContentType(path));
  f.close();
  return true;
}

void handleRoot() {
  if (!serveFile("/index.html")) {
    server.send(200, "text/html; charset=utf-8",
      "<h2>ESP32 OK</h2>"
      "<p>Servidor funcionando, mas <b>SPIFFS vazio</b>.</p>"
      "<p>Faca o upload dos arquivos via <b>Ferramentas &rarr; ESP32 Sketch Data Upload</b>.</p>"
    );
  }
}

void handleCmd() {
  addCORSHeaders();

  if (!server.hasArg("v")) {
    server.send(400, "application/json", "{\"error\":\"missing v param\"}");
    return;
  }

  int cmd = server.arg("v").toInt();
  int pos = -1;

  switch (cmd) {
    case 1: pos = POS_CMD1; break;
    case 2: pos = POS_CMD2; break;
    case 3: pos = POS_CMD3; break;
    default:
      server.send(400, "application/json", "{\"error\":\"invalid cmd\"}");
      return;
  }

  servo.write(pos);

  String response = "{\"ok\":true,\"cmd\":" + String(cmd) + ",\"pos\":" + String(pos) + "}";
  server.send(200, "application/json", response);

  Serial.print("[CMD] ");
  Serial.print(cmd);
  Serial.print(" -> Servo: ");
  Serial.print(pos);
  Serial.println(" graus");
}

void handleOptions() {
  addCORSHeaders();
  server.send(204);
}

void handleNotFound() {
  if (!serveFile(server.uri())) {
    server.send(404, "application/json", "{\"error\":\"not found\"}");
  }
}

void setup() {
  Serial.begin(115200);
  delay(500);

  if (!SPIFFS.begin(true)) {
    Serial.println("[SPIFFS] Falha ao montar!");
  } else {
    Serial.println("[SPIFFS] Montado OK.");
  }

  servo.attach(SERVO_PIN);
  servo.write(POS_CMD1);
  Serial.println("[SERVO] Inicializado - posicao fechada");

  WiFi.softAP(AP_SSID, AP_PASS);
  Serial.print("[WIFI] AP iniciado: ");
  Serial.println(AP_SSID);
  Serial.print("[WIFI] IP: ");
  Serial.println(WiFi.softAPIP());

  server.on("/",    HTTP_GET,     handleRoot);
  server.on("/cmd", HTTP_GET,     handleCmd);
  server.on("/cmd", HTTP_OPTIONS, handleOptions);
  server.onNotFound(handleNotFound);

  server.begin();
  Serial.println("[HTTP] Servidor pronto. Aguardando conexoes...");
}

void loop() {
  server.handleClient();
}