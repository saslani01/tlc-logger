#pragma once
#include "hardware.h"

enum State {
  STATE_NULL,
  STATE_SIGNED_IN,
  STATE_HELP_REQ,
  STATE_HELP_ACK,
  STATE_LOADING,
};

// Events that don't match a transition leave the state unchanged.
State step(State state, Event event);

void updateColorAndVibrate(State state);
const char *stateName(State state);
