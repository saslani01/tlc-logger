#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include "cloud.h"
#include "config.h"

static const int TIMEOUT_MS = 10000;

static bool timeSynced = false;

bool connectWifi() {
  Serial.printf("[WIFI] connecting to %s\n", WIFI_SSID);
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < TIMEOUT_MS) {
    delay(100);
  }

  if (WiFi.status() != WL_CONNECTED) {
    Serial.printf("[WIFI] failed, status %d\n", WiFi.status());
    return false;
  }
  Serial.printf("[WIFI] connected, ip %s\n", WiFi.localIP().toString().c_str());
  return true;
}

bool isWifiConnected() {
  return WiFi.status() == WL_CONNECTED;
}

bool syncTime() {
  configTime(0, 0, NTP_SERVER);

  struct tm now;
  timeSynced = getLocalTime(&now, TIMEOUT_MS);

  if (timeSynced) {
    Serial.println(&now, "[TIME] synced, %Y-%m-%d %H:%M:%S UTC");
  } else {
    Serial.println("[TIME] sync failed");
  }
  return timeSynced;
}

bool isTimeSynced() {
  return timeSynced;
}

bool writeSession(const Session &s) {
  String body;
  body.reserve(200 + 120 * s.helpCount);

  char text[200];
  snprintf(text, sizeof(text),
           "{\"p_id\":\"%s\",\"p_station\":\"%d\",\"p_signed_in\":%lld,\"p_signed_out\":%lld,\"p_help\":[",
           s.id, STATION_ID, (long long)s.signedIn, (long long)s.signedOut);
  body += text;

  for (int i = 0; i < s.helpCount; i++) {
    const HelpSession &h = s.help[i];
    snprintf(text, sizeof(text),
             "%s{\"req_time\":%lld,\"start_time\":%lld,\"tutor\":\"%s\",\"end_time\":%lld}",
             i > 0 ? "," : "", (long long)h.reqTime, (long long)h.startTime, h.tutor, (long long)h.endTime);
    body += text;
  }
  body += "]}";

  WiFiClientSecure client;
  client.useBuiltinCACertBundle();
  client.setHandshakeTimeout(TIMEOUT_MS / 1000);

  HTTPClient http;
  if (!http.begin(client, String(SUPABASE_URL) + "/rest/v1/rpc/write_session")) {
    Serial.println("[DB] SUPABASE_URL in config.h is not a valid URL");
    return false;
  }
  http.setConnectTimeout(TIMEOUT_MS);
  http.setTimeout(TIMEOUT_MS);
  http.addHeader("Content-Type", "application/json");
  http.addHeader("apikey", SUPABASE_KEY);

  int status = http.POST(body);
  bool ok = status >= 200 && status < 300;

  if (ok) {
    Serial.printf("[DB] session %s written, %d help rows\n", s.id, s.helpCount);
  } else if (status < 0) {
    Serial.printf("[DB] not written: %s\n", HTTPClient::errorToString(status).c_str());
  } else {
    Serial.printf("[DB] not written: HTTP %d %s\n", status, http.getString().c_str());
  }
  http.end();
  return ok;
}

void dropWifi() {
  WiFi.disconnect();
  Serial.println("[SIM] wifi dropped");
}
