#include <WiFi.h>
#include <WebServer.h>

#define SSID "[REDACTED]"         //your wifi name
#define PASSWORD "[REDACTED]"  //your wifi password

#define IN1 33
#define IN2 25
#define IN3 26
#define IN4 27
#define ENA 14
#define ENB 12

WebServer server(80);

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void forward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void backward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void turnLeft() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turnRight() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

String buildHTML() {
  String html = "<!DOCTYPE html><html lang='en'><head>";
  html += "<meta charset='UTF-8'>";
  html += "<meta name='viewport' content='width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no'>";
  html += "<title>RC Car</title>";
  html += "<style>";
  html += "* { box-sizing: border-box; margin: 0; padding: 0; }";
  html += "body { background: #111; color: #fff; font-family: sans-serif; display: flex; flex-direction: column; align-items: center; justify-content: center; height: 100vh; user-select: none; -webkit-user-select: none; }";
  html += "h1 { font-size: 1rem; font-weight: 400; letter-spacing: 4px; color: #555; text-transform: uppercase; margin-bottom: 40px; }";
  html += ".controller { display: grid; grid-template-areas: '. up .' 'left stop right' '. down .'; gap: 12px; }";
  html += "button { width: 80px; height: 80px; background: #1a1a1a; border: 1px solid #2a2a2a; border-radius: 12px; color: #fff; font-size: 1.4rem; cursor: pointer; transition: background 0.1s, border-color 0.1s; -webkit-tap-highlight-color: transparent; }";
  html += "button:active { background: #2a2a2a; border-color: #444; }";
  html += ".btn-up { grid-area: up; }";
  html += ".btn-left { grid-area: left; }";
  html += ".btn-stop { grid-area: stop; color: #555; font-size: 0.7rem; letter-spacing: 2px; }";
  html += ".btn-stop:active { color: #fff; }";
  html += ".btn-right { grid-area: right; }";
  html += ".btn-down { grid-area: down; }";
  html += "</style></head><body>";
  html += "<h1>ESP32 RC Car</h1>";
  html += "<div class='controller'>";
  html += "<button class='btn-up' ontouchstart=\"fetch('/forward')\" ontouchend=\"fetch('/stop')\" onmousedown=\"fetch('/forward')\" onmouseup=\"fetch('/stop')\">&#9650;</button>";
  html += "<button class='btn-left' ontouchstart=\"fetch('/left')\" ontouchend=\"fetch('/stop')\" onmousedown=\"fetch('/left')\" onmouseup=\"fetch('/stop')\">&#9664;</button>";
  html += "<button class='btn-stop' onclick=\"fetch('/stop')\">STOP</button>";
  html += "<button class='btn-right' ontouchstart=\"fetch('/right')\" ontouchend=\"fetch('/stop')\" onmousedown=\"fetch('/right')\" onmouseup=\"fetch('/stop')\">&#9654;</button>";
  html += "<button class='btn-down' ontouchstart=\"fetch('/backward')\" ontouchend=\"fetch('/stop')\" onmousedown=\"fetch('/backward')\" onmouseup=\"fetch('/stop')\">&#9660;</button>";
  html += "</div>";
  html += "</body></html>";
  return html;
}

void setup() {
  Serial.begin(115200);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  analogWrite(ENA, 200);
  analogWrite(ENB, 200);

  WiFi.begin(SSID, PASSWORD);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.println("Connected!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  server.on("/", []() { server.send(200, "text/html", buildHTML()); });
  server.on("/forward",  []() { forward();   server.send(200, "text/plain", "OK"); });
  server.on("/backward", []() { backward();  server.send(200, "text/plain", "OK"); });
  server.on("/left",     []() { turnLeft();  server.send(200, "text/plain", "OK"); });
  server.on("/right",    []() { turnRight(); server.send(200, "text/plain", "OK"); });
  server.on("/stop",     []() { stopMotors(); server.send(200, "text/plain", "OK"); });

  server.begin();
  Serial.println("Server started!");
}

void loop() {
  server.handleClient();
}