// ESP32 + L298N DC gear motor speed control from a phone browser
// Needs ESP32 Arduino core 3.x
#include <WiFi.h>
#include <WebServer.h>

const int ENA = 25, IN1 = 26, IN2 = 27;
const char* SSID = "ESP32-Motor";
const char* PASS = "motor1234";   // change this (8+ characters)

WebServer server(80);

const char PAGE[] PROGMEM = R"HTML(
<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Motor control</title>
<style>
:root{color-scheme:light dark}
body{font-family:system-ui,sans-serif;max-width:420px;margin:auto;padding:24px}
output{display:block;font-size:64px;font-weight:700}
input{width:100%;height:48px}
button{width:100%;padding:18px;margin-top:12px;font-size:18px}
#stop{background:#c62828;color:#fff;border:0;border-radius:8px}
</style></head><body>
<h1>Motor control</h1>
<output id="v">0%</output>
<input id="s" type="range" min="0" max="100" value="0" aria-label="Speed">
<button onclick="dir='f';send()">Forward</button>
<button onclick="dir='r';send()">Reverse</button>
<button id="stop" onclick="s.value=0;send()">Stop</button>
<p id="m" role="status"></p>
<script>
let dir='f';
function send(){
  v.textContent=s.value+'%';
  fetch('/set?speed='+s.value+'&dir='+dir)
    .then(()=>m.textContent=dir=='f'?'Forward':'Reverse')
    .catch(()=>m.textContent='Not connected. Join the ESP32-Motor Wi-Fi again.');
}
s.oninput=send;
</script></body></html>
)HTML";

void drive(int percent, bool forward) {
  percent = constrain(percent, 0, 100);
  digitalWrite(IN1, percent && forward);
  digitalWrite(IN2, percent && !forward);
  ledcWrite(ENA, map(percent, 0, 100, 0, 255));
}

void setup() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  ledcAttach(ENA, 1000, 8);
  drive(0, true);

  WiFi.softAP(SSID, PASS);
  server.on("/", []() { server.send_P(200, "text/html", PAGE); });
  server.on("/set", []() {
    drive(server.arg("speed").toInt(), server.arg("dir") != "r");
    server.send(200, "text/plain", "ok");
  });
  server.begin();
}

void loop() {
  server.handleClient();
  if (WiFi.softAPgetStationNum() == 0) drive(0, true);  // stop if phone leaves
}
