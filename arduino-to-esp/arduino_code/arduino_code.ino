#include <SoftwareSerial.h>

SoftwareSerial espSerial(2, 3); // RX, TX

void setup() {
  Serial.begin(9600);
  espSerial.begin(9600);
}

void loop() {
  espSerial.println("Hello from Arduino");

  Serial.println("Sent to ESP8266");

  delay(1000);
}