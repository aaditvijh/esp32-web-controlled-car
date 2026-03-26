#include <WiFi.h>
#include <WebServer.h>

#define SSID "your-wifi-name"         //your wifi name
#define PASSWORD "your-wifi-password" //your wifi password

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
  // Fixes the garbled characters (â—„)
  html += "<meta charset='UTF-8'>";
  html += "<meta name='viewport' content='width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no'>";
  html += "<title>--ESP32 RC Car--</title>";
  html += "<style>";
  
  // Base Theme
  html += "body { background: radial-gradient(circle at center, #1b2735 0%, #090a0f 100%); color: #00d4ff; font-family: 'Segoe UI', Roboto, sans-serif; text-align: center; margin: 0; height: 100vh; overflow: hidden; user-select: none; -webkit-user-select: none; }";
  
  // Header Polish
  html += "h1 { font-weight: 100; letter-spacing: 8px; text-transform: uppercase; margin-top: 40px; color: #fff; text-shadow: 0 0 15px rgba(0,212,255,0.6); font-size: 1.5rem; }";
  
  // Grid Layout
  html += ".controller { display: grid; grid-template-areas: '. up .' 'left stop right' '. down .'; grid-gap: 25px; justify-content: center; align-content: center; height: 60vh; margin-top: 20px; }";
  
  // High-Tech Button Styling
  html += "button { width: 85px; height: 85px; background: rgba(255, 255, 255, 0.03); border: 1px solid rgba(0, 212, 255, 0.3); border-radius: 18px; color: #00d4ff; font-size: 1.8rem; cursor: pointer; backdrop-filter: blur(5px); transition: all 0.2s cubic-bezier(0.4, 0, 0.2, 1); display: flex; align-items: center; justify-content: center; box-shadow: 0 4px 15px rgba(0,0,0,0.5); }";
  
  // Interactive States
  html += "button:active { transform: scale(0.9); background: rgba(0, 212, 255, 0.2); border-color: #00d4ff; box-shadow: 0 0 30px rgba(0, 212, 255, 0.5); color: #fff; }";
  
  // Specific Button Colors
  html += ".btn-up { grid-area: up; } .btn-left { grid-area: left; }";
  html += ".btn-stop { grid-area: stop; border-color: rgba(255, 75, 43, 0.4); color: #ff4b2b; font-size: 1.4rem; font-weight: bold; }";
  html += ".btn-stop:active { background: rgba(255, 75, 43, 0.2); border-color: #ff4b2b; box-shadow: 0 0 30px rgba(255, 75, 43, 0.5); }";
  html += ".btn-right { grid-area: right; } .btn-down { grid-area: down; }";
  
  // Status Footer
  html += ".status { position: absolute; bottom: 30px; width: 100%; opacity: 0.4; font-size: 0.7rem; letter-spacing: 2px; }";
  
  html += "</style></head><body>";
  html += "<h1>Intercept OS</h1>";
  
  html += "<div class='controller'>";
  // Using Hex codes for symbols ensures better compatibility
  html += "<button class='btn-up' ontouchstart=\"fetch('/forward')\" ontouchend=\"fetch('/stop')\" onmousedown=\"fetch('/forward')\" onmouseup=\"fetch('/stop')\">&#9650;</button>";
  html += "<button class='btn-left' ontouchstart=\"fetch('/left')\" ontouchend=\"fetch('/stop')\" onmousedown=\"fetch('/left')\" onmouseup=\"fetch('/stop')\">&#9664;</button>";
  html += "<button class='btn-stop' onclick=\"fetch('/stop')\">STOP</button>";
  html += "<button class='btn-right' ontouchstart=\"fetch('/right')\" ontouchend=\"fetch('/stop')\" onmousedown=\"fetch('/right')\" onmouseup=\"fetch('/stop')\">&#9654;</button>";
  html += "<button class='btn-down' ontouchstart=\"fetch('/backward')\" ontouchend=\"fetch('/stop')\" onmousedown=\"fetch('/backward')\" onmouseup=\"fetch('/stop')\">&#9660;</button>";
  html += "</div>";
  
  html += "<div class='status'>----------------------------------------------------------------------------------------------</div>";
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