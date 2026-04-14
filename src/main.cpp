#include <Arduino.h>

const int hallPin = 21;

const unsigned long STALL_TIMEOUT = 2000000;
const unsigned long DEBOUNCE_TIME = 2000;

volatile unsigned long lastPulseTime = 0;
volatile unsigned long interval = 0;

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
}

void loop() {
    unsigned long lastInt;
    unsigned long lastTime;
    
    noInterrupts();

    lastInt = interval;
    lastTime = lastPulseTime;
    interrupts();

    unsigned long now = micros();
    float rpm = 0;

    // check if motor has stalled
    if (now - lastTime < STALL_TIMEOUT && lastInt > 0) {
        rpm = 60000000.0 / lastInt;
    }

    Serial.print("RPM: ");
    Serial.println(rpm, 2);

    delay(200);
}