#include <SoftwareSerial.h>

SoftwareSerial espSerial(2, 3); // RX, TX

void setup() {
  Serial.begin(9600);
  espSerial.begin(9600);
}

void loop() {

  // Send Arduino -> ESP8266
  espSerial.println("Hello from Arduino");

  // Receive ESP8266 -> Arduino
  if (espSerial.available()) {
    String data = espSerial.readStringUntil('\n');

    Serial.print("ESP8266: ");
    Serial.println(data);
  }

  delay(1000);
}