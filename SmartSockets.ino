
#include "arduino_secrets.h"
#include "thingProperties.h"

#define ESP32_LIGHT_PIN 2 //used for direct testing
#define LIGHT_PIN 4
#define FAN_PIN 5

void setup() {
  Serial.begin(9600);
  delay(1500);

  pinMode(ESP32_LIGHT_PIN, OUTPUT);
  pinMode(LIGHT_PIN, OUTPUT);
  pinMode(FAN_PIN, OUTPUT);

  digitalWrite(ESP32_LIGHT_PIN, LOW);
  digitalWrite(LIGHT_PIN, LOW);
  digitalWrite(FAN_PIN, LOW);

  initProperties();

  ArduinoCloud.begin(ArduinoIoTPreferredConnection);

  setDebugMessageLevel(2);
  ArduinoCloud.printDebugInfo();
}

void loop() {
  ArduinoCloud.update();
}

// Existing ESP32 Light
void onEsp32LightChange() {
  digitalWrite(ESP32_LIGHT_PIN, ESP32Light ? HIGH : LOW);
  Serial.println(ESP32Light ? "ESP32 Light ON" : "ESP32 Light OFF");
}

// Light
void onLightChange() {
  digitalWrite(LIGHT_PIN, Light ? HIGH : LOW);
  Serial.println(Light ? "Light ON" : "Light OFF");
}

// Fan
void onFanChange() {
  digitalWrite(FAN_PIN, Fan ? HIGH : LOW);
  Serial.println(Fan ? "Fan ON" : "Fan OFF");
}
