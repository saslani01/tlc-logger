#include <Arduino.h>
#include <SPI.h>
#include <MFRC522.h>
#include <Adafruit_NeoPixel.h>
#include "hardware.h"

static const int LED_PIN = 4;
static const int NUM_LEDS = 256;  // 64 for an 8x8 matrix
static const int BRIGHTNESS = 10;  // low, the matrix runs on USB power
static const int BUTTON_PIN = 21;  // HIGH = pressed
static const int RFID_SS_PIN = 5;
static const int RFID_RST_PIN = 22;

static const unsigned long HOLD_MS = 1000;
static const unsigned long DEBOUNCE_MS = 50;

static Adafruit_NeoPixel strip(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);
static MFRC522 rfid(RFID_SS_PIN, RFID_RST_PIN);

// Same order as Color
static const uint32_t COLORS[] = {
  Adafruit_NeoPixel::Color(0, 0, 0),      // OFF
  Adafruit_NeoPixel::Color(0, 255, 0),    // GREEN
  Adafruit_NeoPixel::Color(255, 0, 0),    // RED
  Adafruit_NeoPixel::Color(0, 0, 255),    // BLUE
  Adafruit_NeoPixel::Color(128, 0, 128),  // PURPLE
};

static char cardUid[21] = "";

static bool lastState = LOW;
static bool pressed = false;
static bool holdReported = false;
static unsigned long pressStart = 0;
static unsigned long lastChange = 0;

void hardwareBegin() {
  pinMode(BUTTON_PIN, INPUT_PULLDOWN);

  strip.begin();
  strip.setBrightness(BRIGHTNESS);
  strip.clear();
  strip.show();

  SPI.begin();
  rfid.PCD_Init();
}

static Event pollButton() {
  bool state = digitalRead(BUTTON_PIN);

  if (state != lastState) {
    lastChange = millis();
    lastState = state;
  }
  if (millis() - lastChange < DEBOUNCE_MS) return EVENT_NONE;

  if (state == HIGH && !pressed) {
    pressed = true;
    holdReported = false;
    pressStart = millis();
  }

  if (state == HIGH && pressed && !holdReported && millis() - pressStart >= HOLD_MS) {
    holdReported = true;
    return EVENT_HOLD;
  }

  if (state == LOW && pressed) {
    pressed = false;
    if (!holdReported) return EVENT_PRESS;
  }
  return EVENT_NONE;
}

static Event pollCard() {
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) return EVENT_NONE;

  for (byte i = 0; i < rfid.uid.size; i++) {
    snprintf(cardUid + i * 2, 3, "%02X", rfid.uid.uidByte[i]);
  }
  rfid.PICC_HaltA();
  return EVENT_TAP;
}

Event pollEvent() {
  Event event = pollButton();
  if (event != EVENT_NONE) return event;
  return pollCard();
}

const char *lastCardUid() {
  return cardUid;
}

void setLed(Color color) {
  strip.fill(COLORS[color]);
  strip.show();
}

void vibrate(int times) {
  // No vibration motor wired yet.
}

/* simulate-hardware implementation */

// #include <Arduino.h>
// #include "hardware.h"
// #include "cloud.h"

// static const char *COLOR_NAMES[] = { "OFF", "GREEN", "RED", "BLUE", "PURPLE" };

// void hardwareBegin() {
//   Serial.println("[SIM] 0 = hold button, 1 = press button, 2 = tap card, wifi = drop wifi");
// }

// Event pollEvent() {
//   if (!Serial.available()) return EVENT_NONE;

//   String line = Serial.readStringUntil('\n');
//   line.trim();
//   Serial.printf("-> %s\n", line.c_str());

//   if (line == "0") return EVENT_HOLD;
//   if (line == "1") return EVENT_PRESS;
//   if (line == "2") return EVENT_TAP;
//   if (line == "wifi") dropWifi();
//   return EVENT_NONE;
// }

// const char *lastCardUid() {
//   return "A1B2C3D4";
// }

// void setLed(Color color) {
//   Serial.printf("[LED] %s\n", COLOR_NAMES[color]);
// }

// void vibrate(int times) {
//   if (times > 0) Serial.printf("[VIBRATE] x%d\n", times);
// }
