#include "arduino_secrets.h"
#include "thingProperties.h"

#define SWITCH_1_PIN 2
#define SWITCH_2_PIN 4
#define SWITCH_3_PIN 5

const uint8_t SWITCH_PINS[] = { SWITCH_1_PIN, SWITCH_2_PIN, SWITCH_3_PIN };

/**
 * Updates a relay output pin and logs the switch state to Serial.
 */
void setSwitchState(uint8_t switchNumber, uint8_t pin, bool state) {
  digitalWrite(pin, state ? HIGH : LOW);
  Serial.print("Switch ");
  Serial.print(switchNumber);
  Serial.println(state ? " ON" : " OFF");
}

void setup() {
  Serial.begin(9600);
  delay(1500);

  for (uint8_t pin : SWITCH_PINS) {
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
  }

  initProperties();

  ArduinoCloud.begin(ArduinoIoTPreferredConnection);

  setDebugMessageLevel(2);
  ArduinoCloud.printDebugInfo();
}

void loop() {
  ArduinoCloud.update();
}

void onSwitch1Change() {
  setSwitchState(1, SWITCH_1_PIN, Switch1 ? true : false);
}

void onSwitch2Change() {
  setSwitchState(2, SWITCH_2_PIN, Switch2 ? true : false);
}

void onSwitch3Change() {
  setSwitchState(3, SWITCH_3_PIN, Switch3 ? true : false);
}
