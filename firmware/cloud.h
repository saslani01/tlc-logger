#pragma once
#include "session.h"


bool connectWifi();
bool isWifiConnected();

bool syncTime();
bool isTimeSynced();

bool writeSession(const Session &session);

// The "wifi" console command, for testing reconnects.
void dropWifi();
