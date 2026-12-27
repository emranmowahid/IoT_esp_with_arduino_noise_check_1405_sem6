#include <SoftwareSerial.h>
#include <ArduinoJson.h>

SoftwareSerial espSerial(2, 3); // RX, TX
unsigned long lastReport = 0;

int alarmPin = 4;
int gasPin = 5;
int gasSensorPin = A0;

bool alarmState = false;
bool gasState = false;

void setup() {
  Serial.begin(9600);
  espSerial.begin(9600);
  pinMode(alarmPin, OUTPUT);
  pinMode(gasPin, OUTPUT);

  updatePins();
  sendStatus();
}

void loop() {

  receiveCommand();

  if (millis() - lastReport >= 2500) {
    lastReport = millis();
    checkGas();
  }

}



void receiveCommand() {
  if (!espSerial.available()) {
    return;
  }
  String json = espSerial.readStringUntil('\n');
  JsonDocument doc;
  
  DeserializationError error = deserializeJson(doc, json);
  if (error) {
    Serial.println("Invalid Json received from esp");
    return;
  }

  const char* device = doc["device"];
  bool state = doc["state"];

  if (strcmp(device, "alarm") == 0) {
    alarmState = state;
  }
  updatePins();
  Serial.print("command: ");
  Serial.println(json);
}

void updatePins() {
  digitalWrite(alarmPin, alarmState);
  digitalWrite(gasPin, gasState);
  sendStatus();
}

void sendStatus() {
  JsonDocument doc;
  doc["alarm"] = alarmState;
  doc["gas"] = gasState;
  serializeJson(doc, espSerial);
  espSerial.println();
}

void checkGas() {
  int gasValue = analogRead(gasSensorPin);

  Serial.print("gas Value: ");
  Serial.println(gasValue);

  bool newGasState = gasValue > 150;

  if (newGasState != gasState) {
    gasState = newGasState;
    updatePins();
  }
}









