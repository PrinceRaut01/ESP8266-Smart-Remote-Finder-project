#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// Wi-Fi
const char* ssid = "hi";
const char* password = "12345678";

// Pins
#define LED_PIN D2
#define BUZZER_PIN D1
#define SOUND_PIN D5

ESP8266WebServer server(80);

// Variables
bool ledOn = false;
bool blinking = false;
bool buzzerOn = false;

unsigned long previousMillis = 0;
const int interval = 500;

unsigned long clapTime1 = 0, clapTime2 = 0;
const int clapGap = 400;

// Setup
void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(SOUND_PIN, INPUT);
  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  WiFi.softAP(ssid, password);
  Serial.print("AP started: ");
  Serial.println(WiFi.softAPIP());

  // Routes
  server.on("/", handleRoot);
  server.on("/status", handleStatus);

  server.on("/LED", []() {
    if (server.hasArg("mode")) {
      String mode = server.arg("mode");
      if (mode == "on") {
        blinking = false;
        ledOn = true;
        digitalWrite(LED_PIN, HIGH);
      } else if (mode == "off") {
        blinking = false;
        ledOn = false;
        digitalWrite(LED_PIN, LOW);
      } else if (mode == "blink") {
        blinking = true;
        ledOn = false;
      }
    }
    server.send(200, "text/plain", "OK");
  });

  server.on("/BUZZER", []() {
    if (server.hasArg("state")) {
      String state = server.arg("state");
      if (state == "on") {
        buzzerOn = true;
        digitalWrite(BUZZER_PIN, LOW);
      } else {
        buzzerOn = false;
        digitalWrite(BUZZER_PIN, HIGH);
      }
    }
    server.send(200, "text/plain", "OK");
  });

  server.begin();
  Serial.println("Server started.");
}

void loop() {
  server.handleClient();
  handleBlink();
  handleDoubleClap();
}

// LED Blink
void handleBlink() {
  if (blinking) {
    unsigned long now = millis();
    if (now - previousMillis >= (unsigned long)interval) {
      previousMillis = now;
      digitalWrite(LED_PIN, !digitalRead(LED_PIN));
    }
  }
}

// Clap
void handleDoubleClap() {
  static bool lastState = LOW;
  bool current = digitalRead(SOUND_PIN);

  if (current == HIGH && lastState == LOW) {
    unsigned long now = millis();
    if (clapTime1 == 0) clapTime1 = now;
    else {
      clapTime2 = now;
      if (clapTime2 - clapTime1 < clapGap) {
        buzzerOn = !buzzerOn;
        digitalWrite(BUZZER_PIN, buzzerOn ? LOW : HIGH);
        clapTime1 = clapTime2 = 0;
      } else clapTime1 = now;
    }
  }
  lastState = current;
}

// Web Page
void handleRoot() {
  String page = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Smart Remote Finder</title>
<style>
body {
  font-family: Arial, sans-serif;
  text-align: center;
  background: #f2f2f2;
  color: #222;
  padding: 15px;
}
.container {
  background: white;
  padding: 25px;
  border-radius: 10px;
  display: inline-block;
  box-shadow: 0 0 8px rgba(0,0,0,0.2);
  max-width: 330px;
}
h2 { color: #333; margin-bottom: 10px; }
.section {
  margin: 18px 0;
  padding: 8px;
  border: 1px solid #ddd;
  border-radius: 8px;
  background: #fafafa;
}
label {
  font-weight: bold;
  font-size: 16px;
}
button {
  padding: 10px 20px;
  font-size: 15px;
  border: none;
  background: #0078d7;
  color: white;
  border-radius: 6px;
  cursor: pointer;
  margin-top: 10px;
}
button:hover { background: #005fa3; }
p { margin-top: 20px; font-size: 14px; color: #444; }
.status {
  font-size: 16px;
  margin-top: 8px;
  color: #0078d7;
}

/* Modern Switch */
.switch {
  position: relative;
  display: inline-block;
  width: 60px;
  height: 32px;
  margin-top: 10px;
}
.switch input {
  opacity: 0;
  width: 0;
  height: 0;
}
.slider {
  position: absolute;
  cursor: pointer;
  top: 0; left: 0; right: 0; bottom: 0;
  background-color: #ccc;
  border-radius: 30px;
  transition: background-color 0.2s;
}
.slider:before {
  position: absolute;
  content: "";
  height: 24px;
  width: 24px;
  left: 4px;
  bottom: 4px;
  background-color: white;
  border-radius: 50%;
  transition: transform 0.2s;
}
input:checked + .slider {
  background-color: #0078d7;
}
input:checked + .slider:before {
  transform: translateX(28px);
}
</style>
</head>
<body>
<div class="container">
<h2>Smart Remote Finder</h2>
<p>Control LED, Buzzer or use double clap.</p>

<div class="section">
  <label>LED Control</label><br>
  <button id="ledBtn" onclick="cycleLED()">Loading...</button>
  <div class="status" id="ledStatus"></div>
</div>

<div class="section">
  <label>Buzzer</label><br>
  <label class="switch">
    <input type="checkbox" id="buzzerSwitch" onchange="toggleBuzzer()">
    <span class="slider"></span>
  </label>
</div>

<p>Double clap to locate your device</p>
</div>

<script>
let ledMode = "off";

function cycleLED(){
  if (ledMode === "off") ledMode = "on";
  else if (ledMode === "on") ledMode = "blink";
  else ledMode = "off";
  fetch('/LED?mode=' + ledMode);
  updateButton();
}

function updateButton(){
  const btn = document.getElementById('ledBtn');
  const stat = document.getElementById('ledStatus');
  if (ledMode === "on") {
    btn.innerText = "LED: OFF";
    btn.style.background = "#888";
    stat.innerText = "LED is OFF";
  } else if (ledMode === "off") {
    btn.innerText = "LED: ON";
    btn.style.background = "#0078d7";
    stat.innerText = "LED is ON";
  } else if (ledMode === "blink") {
    btn.innerText = "LED: BLINK";
    btn.style.background = "#ffaa00";
    stat.innerText = "LED is BLINKING";
  }
}

function toggleBuzzer(){
  const buz = document.getElementById('buzzerSwitch').checked;
  fetch('/BUZZER?state='+(buz ? 'on' : 'off'));
}

function updateStatus(){
  fetch('/status').then(r=>r.json()).then(d=>{
    ledMode = d.led;
    document.getElementById('buzzerSwitch').checked = (d.buzzer === 'on');
    updateButton();
  });
}

setInterval(updateStatus,1000);
updateStatus();
</script>
</body>
</html>
)rawliteral";
  server.send(200, "text/html", page);
}

// Status JSON
void handleStatus() {
  String json = "{";
  json += "\"led\":\"" + String(blinking ? "blink" : (ledOn ? "on" : "off")) + "\",";
  json += "\"buzzer\":\"" + String(buzzerOn ? "on" : "off") + "\"";
  json += "}";
  server.send(200, "application/json", json);
}
