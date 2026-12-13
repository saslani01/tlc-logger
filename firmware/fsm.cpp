#include <Arduino.h>
#include <sys/time.h>
#include "fsm.h"
#include "config.h"
#include "session.h"
#include "cloud.h"

static Session session;

struct Feedback {
  Color color;
  int vibrations;
};

// Indexed by State.
static const Feedback FEEDBACK[] = {
  { COLOR_OFF,    0 },  // STATE_NULL
  { COLOR_GREEN,  1 },  // STATE_SIGNED_IN
  { COLOR_RED,    2 },  // STATE_HELP_REQ
  { COLOR_BLUE,   1 },  // STATE_HELP_ACK
  { COLOR_PURPLE, 0 },  // STATE_LOADING
};

static const char *STATE_NAMES[] = { "NULL", "SIGNED_IN", "HELP_REQ", "HELP_ACK", "LOADING" };

void updateColorAndVibrate(State state) {
  setLed(FEEDBACK[state].color);
  vibrate(FEEDBACK[state].vibrations);
}

const char *stateName(State state) {
  return STATE_NAMES[state];
}

// step() only runs these handlers when the clock is synced.

static void onSignIn() {
  timeval tv;
  gettimeofday(&tv, nullptr);

  session = {};
  session.signedIn = tv.tv_sec;
  long long microseconds = tv.tv_sec * 1000000LL + tv.tv_usec;
  snprintf(session.id, sizeof(session.id), "%d_%lld", STATION_ID, microseconds);
}

static void onSignOut() {
  session.signedOut = time(nullptr);
  updateColorAndVibrate(STATE_LOADING);

  if (!isWifiConnected()) connectWifi();
  if (isWifiConnected()) {
    writeSession(session);
  } else {
    Serial.println("[DB] no wifi, session not written");
  }
}

static void onRequestHelp() {
  session.openHelp = {};
  session.openHelp.reqTime = time(nullptr);
}

static void onAckHelp() {
  session.openHelp.startTime = time(nullptr);
  strlcpy(session.openHelp.tutor, lastCardUid(), sizeof(session.openHelp.tutor));
}

static void closeHelp() {
  if (session.helpCount == MAX_HELP_SESSIONS) {
    Serial.println("[WARN] help list full, request not recorded");
    return;
  }
  session.openHelp.endTime = time(nullptr);
  session.help[session.helpCount] = session.openHelp;
  session.helpCount++;
}

static void onCancelHelp() {
  closeHelp();
}

static void onFinishHelp() {
  closeHelp();
}

struct Transition {
  State from;
  Event event;
  State to;
  void (*handler)();
};

// Help always ends back in SIGNED_IN, so nobody signs out with a request open.
static const Transition TRANSITIONS[] = {
  { STATE_NULL,      EVENT_HOLD,  STATE_SIGNED_IN, onSignIn      },
  { STATE_SIGNED_IN, EVENT_HOLD,  STATE_NULL,      onSignOut     },
  { STATE_SIGNED_IN, EVENT_PRESS, STATE_HELP_REQ,  onRequestHelp },
  { STATE_HELP_REQ,  EVENT_PRESS, STATE_SIGNED_IN, onCancelHelp  },
  { STATE_HELP_REQ,  EVENT_TAP,   STATE_HELP_ACK,  onAckHelp     },
  { STATE_HELP_ACK,  EVENT_TAP,   STATE_SIGNED_IN, onFinishHelp  },
};

State step(State state, Event event) {
  for (Transition t : TRANSITIONS) {
    if (t.from != state || t.event != event) continue;

    if (isTimeSynced()) {
      t.handler();
    } else if (t.to == STATE_NULL) {
      updateColorAndVibrate(STATE_LOADING);
      if (!isWifiConnected()) connectWifi();
      if (isWifiConnected()) syncTime();
    }

    updateColorAndVibrate(t.to);
    return t.to;
  }
  return state;
}
