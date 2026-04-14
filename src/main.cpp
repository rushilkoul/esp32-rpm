#include <Arduino.h>
#include <WiFi.h>
#include <ESPAsyncWebServer.h>

const int hallPin = 21;

const unsigned long STALL_TIMEOUT = 2000000;
const unsigned long DEBOUNCE_TIME = 2000;

volatile unsigned long lastPulseTime = 0;
volatile unsigned long interval = 0;
float currentRPM = 0;
unsigned long lastUpdate = 0;

AsyncWebServer server(80);
AsyncWebSocket ws("/ws");

const char index_html[] PROGMEM = R"rawliteral(
    <!DOCTYPE HTML><html>
    <head>
      <title>ESP32 RPM</title>
      <style>
        body { font-family: sans-serif; text-align: center; background: #1a1a1a; color: #ffffff; display: flex; align-items: center; justify-content: center; width: 98vw; height: 88vh;}
        .container { margin-top: 50px; }
        #rpm { font-size: 22vw; font-weight: bold; color: #06f85f}
        .unit { font-size: 10vw; color: #888; }
        h3 {font-size: 6vw; color: #00b7ff}
      </style>
    </head>
    <body>
      <div class="container">
        <h2>LIVE MOTOR SPEED</h2>
        <h3>Physics - II PBL</h3>
        <h3>Abhigya, Rushil & Dheer</h3>
        <div id="rpm">0</div>
        <div class="unit">RPM</div>
      </div>
      <script>
        var gateway = `ws://${window.location.hostname}/ws`;
        var websocket;
    
        function initWebSocket() {
          websocket = new WebSocket(gateway);
          websocket.onmessage = function(event) {
            document.getElementById('rpm').innerHTML = event.data;
          };
          websocket.onclose = function() { setTimeout(initWebSocket, 2000); };
        }
        window.onload = initWebSocket;
      </script>
    </body>
    </html>)rawliteral";

void IRAM_ATTR onPulse() {
    unsigned long now = micros();
    if (now - lastPulseTime > DEBOUNCE_TIME) {
        interval = now - lastPulseTime;
        lastPulseTime = now;
    }
}

void setup() {
    Serial.begin(115200);

    pinMode(hallPin, INPUT_PULLUP);
    attachInterrupt(digitalPinToInterrupt(hallPin), onPulse, FALLING);

    WiFi.softAP("Rushil's ESP32", "12345678");

    server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
        request->send(200, "text/html", index_html);
    });

    server.addHandler(&ws);
    server.begin();
}

void loop() {
    unsigned long lastInt;
    unsigned long lastTime;
    
    noInterrupts();

    lastInt = interval;
    lastTime = lastPulseTime;
    interrupts();

    unsigned long now = micros();

    // check if motor has stalled
    if (now - lastTime < STALL_TIMEOUT && lastInt > 0) {
        currentRPM = 60000000.0 / lastInt;
    }
    else currentRPM = 0;

    if (millis() - lastUpdate > 100) {
        ws.textAll(String(currentRPM, 1));
        lastUpdate = millis();
    }

    delay(200);
}