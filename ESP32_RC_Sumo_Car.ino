#include <WiFi.h>
#include <WebServer.h>

// Motor driver pins (L298N)
#define IN1 26
#define IN2 25
#define IN3 14
#define IN4 27
#define ENA 32
#define ENB 33

// PWM setup
const int freq = 1000;
const int pwmChannelA = 0;
const int pwmChannelB = 1;
const int resolution = 8;
int speedValue = 200; // speed range 0–255

// Create a Wi-Fi Access Point
const char* ssid = "Gojo";
const char* password = "12345678";  // optional password (min 8 chars)

WebServer server(80);

// HTML control page
String htmlPage = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <title>ESP32 Car Control</title>
  <style>
    body { text-align:center; background:#101010; color:white; font-family:Arial; }
    h2 { margin-top:20px; }
    button {
      width:120px; height:60px; margin:10px;
      font-size:20px; border:none; border-radius:12px;
      background:#1e90ff; color:white;
    }
    button:active { background:#0077ff; }
  </style>
</head>
<body>
  <h2>🚗 ESP32 Wi-Fi Car Control</h2>
  <button onclick="fetch('/forward')">Forward</button><br>
  <button onclick="fetch('/left')">Left</button>
  <button onclick="fetch('/stop')">Stop</button>
  <button onclick="fetch('/right')">Right</button><br>
  <button onclick="fetch('/backward')">Backward</button>
</body>
</html>
)rawliteral";

void setup() {
  Serial.begin(115200);

  // Motor pin setup
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  ledcSetup(pwmChannelA, freq, resolution);
  ledcSetup(pwmChannelB, freq, resolution);
  ledcAttachPin(ENA, pwmChannelA);
  ledcAttachPin(ENB, pwmChannelB);

  // Start Access Point
  WiFi.softAP(ssid, password);
  IPAddress IP = WiFi.softAPIP();
  Serial.println("🚗 ESP32 Car Access Point Started!");
  Serial.print("Connect your phone to Wi-Fi: ");
  Serial.println(ssid);
  Serial.print("Then open this link: http://");
  Serial.println(IP);

  // Web server routes
  server.on("/", []() { server.send(200, "text/html", htmlPage); });
  server.on("/forward", []() { backward(); server.send(200, "text/plain", "Forward (Reversed)"); });
  server.on("/backward", []() { forward(); server.send(200, "text/plain", "Backward (Reversed)"); });
  server.on("/left", []() { left(); server.send(200, "text/plain", "Left"); });
  server.on("/right", []() { right(); server.send(200, "text/plain", "Right"); });
  server.on("/stop", []() { stopMotors(); server.send(200, "text/plain", "Stop"); });

  server.begin();
  Serial.println("Web Server Ready!");
}

void loop() {
  server.handleClient();
}

// ---------------- Motor Control ----------------
void forward() {
  Serial.println("Forward");
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  ledcWrite(pwmChannelA, speedValue);
  ledcWrite(pwmChannelB, speedValue);
}

void backward() {
  Serial.println("Backward");
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
  ledcWrite(pwmChannelA, speedValue);
  ledcWrite(pwmChannelB, speedValue);
}

void left() {
  Serial.println("Left");
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  ledcWrite(pwmChannelA, speedValue);
  ledcWrite(pwmChannelB, speedValue);
}

void right() {
  Serial.println("Right");
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
  ledcWrite(pwmChannelA, speedValue);
  ledcWrite(pwmChannelB, speedValue);
}

void stopMotors() {
  Serial.println("Stop");
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
  ledcWrite(pwmChannelA, 0);
  ledcWrite(pwmChannelB, 0);
}