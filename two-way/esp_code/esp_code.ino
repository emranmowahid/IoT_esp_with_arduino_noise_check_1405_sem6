#include <SoftwareSerial.h>

SoftwareSerial arduinoSerial(D5, D6); // RX, TX

void setup() {
  Serial.begin(115200);        // PC Serial Monitor
  arduinoSerial.begin(9600);   // Arduino communication
}

void loop() {

  // Receive Arduino -> ESP8266
  if (arduinoSerial.available()) {
    String data = arduinoSerial.readStringUntil('\n');

    Serial.print("Arduino: ");
    Serial.println(data);
  }

  // Send ESP8266 -> Arduino
  arduinoSerial.println("Hello from ESP8266");

  delay(1000);
}