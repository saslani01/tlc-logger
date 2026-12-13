#include "Arduino.h"
#include "fsm.h"
#include "hardware.h"
#include "cloud.h"

State state = STATE_NULL;

void setup() {
  Serial.begin(115200);
  hardwareBegin();

  updateColorAndVibrate(STATE_LOADING);
  if (connectWifi()) syncTime();
  updateColorAndVibrate(state);
}

void loop() {
  Event event = pollEvent();
  if (event == EVENT_NONE) return;

  state = step(state, event);
  Serial.printf("[STATE] %s\n", stateName(state));
}
