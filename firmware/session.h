#pragma once
#include <time.h>
#include "config.h"

struct HelpSession {
  time_t reqTime;
  time_t startTime;
  time_t endTime;    // cancel or finish time
  char tutor[21];
};

struct Session {
  char id[32];  // "<station>_<sign-in time in microseconds>"
  time_t signedIn;
  time_t signedOut;
  HelpSession openHelp;                 // request in progress
  HelpSession help[MAX_HELP_SESSIONS];  // closed requests
  int helpCount;
};
