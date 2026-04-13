#include <Arduino.h>

const int hallPin = 21;

volatile unsigned long lastPulseTime = 0;
volatile unsigned long interval = 0;
volatile bool hasPulse = false;

void IRAM_ATTR onPulse() {
    unsigned long now = micros();
    interval = now - lastPulseTime;
    lastPulseTime = now;
    hasPulse = true;
}

void setup() {
    Serial.begin(115200);
    delay(1000);
    Serial.println("=== START ===");

    pinMode(hallPin, INPUT_PULLUP);
    attachInterrupt(digitalPinToInterrupt(hallPin), onPulse, FALLING);
}

void loop() {
    noInterrupts();
    unsigned long lastTime = lastPulseTime;
    unsigned long lastInterval = interval;
    bool valid = hasPulse;
    interrupts();

    if (!valid || lastInterval == 0) {
        Serial.println("RPM: 0");
        delay(100);
        return;
    }

    unsigned long now = micros();
    unsigned long timeSinceLastPulse = now - lastTime;

    float rpm = 60.0 * 1000000.0 / (lastInterval + timeSinceLastPulse);
    if (rpm < 1.0) rpm = 0;
    
    Serial.print("RPM: ");
    Serial.println(rpm, 2);

    delay(100);
}