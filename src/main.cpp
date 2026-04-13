#include <Arduino.h>

const int hallPin = 5;

void setup() {
    Serial.begin(115200);
    pinMode(hallPin, INPUT_PULLUP);
}

void loop() {
    int val = digitalRead(hallPin);
    Serial.println(val);
    delay(100);
}