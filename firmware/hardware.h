#pragma once

enum Event {
  EVENT_HOLD = 0,   // student holds the button
  EVENT_PRESS = 1,  // student presses the button
  EVENT_TAP = 2,    // tutor taps a card
  EVENT_NONE,
};

enum Color {
  COLOR_OFF,
  COLOR_GREEN,
  COLOR_RED,
  COLOR_BLUE,
  COLOR_PURPLE,
};

void hardwareBegin();

Event pollEvent();

const char *lastCardUid();

void setLed(Color color);
void vibrate(int times);
