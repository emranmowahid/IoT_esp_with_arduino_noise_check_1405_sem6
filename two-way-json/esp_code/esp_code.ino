#include <SoftwareSerial.h>
#include <ArduinoJson.h>

SoftwareSerial arduinoSerial(D5, D6); // RX, TX
unsigned long lastSend = 0;
bool state = false;

void setup() {
  Serial.begin(9600);
  arduinoSerial.begin(9600);
}

void loop() {
  if (millis() - lastSend >= 1000) {
    lastSend = millis();
    JsonDocument doc;
    doc["device"] = "alarm";
    doc["state"] = state;
    serializeJson(doc, arduinoSerial);
    arduinoSerial.println();
    state = !state;
  }

  if (arduinoSerial.available()) {
    String data = arduinoSerial.readStringUntil('\n');
    Serial.print("Received: ");
    Serial.println(data);
  }
}