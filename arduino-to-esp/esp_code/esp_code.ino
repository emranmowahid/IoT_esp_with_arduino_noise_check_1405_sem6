#include <SoftwareSerial.h>

SoftwareSerial arduinoSerial(D5, D6); // RX, TX

void setup() {
  Serial.begin(115200);
  arduinoSerial.begin(9600);

  Serial.println("ESP8266 started");
}

void loop() {
  if (arduinoSerial.available()) {
    String data = arduinoSerial.readStringUntil('\n');

    Serial.print("Arduino sent: ");
    Serial.println(data);
  }
}