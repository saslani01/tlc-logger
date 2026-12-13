# tlc-logger

Automated data collection for a tutoring center. Students sign in and request help with a button at their seat, tutors respond by tapping a card, and each visit is saved to a database for reporting.

## Layout

- poc/ Python simulation used to design the system
- firmware/ ESP32 firmware
- sql-scripts/ database setup
- report.py stats from the exported tables

## Setup

1. Run the two files in sql-scripts/ in the Supabase SQL editor.
2. Fill in firmware/config.h.
3. Install Adafruit NeoPixel and MFRC522, then flash firmware/ to an ESP32.

## Wiring

| Part | ESP32 |
|---|---|
| RC522 SDA, SCK, MOSI, MISO, RST | GPIO 5, 18, 23, 19, 22 |
| Button OUT | GPIO 21 |
| Matrix DIN | GPIO 4 |
| RC522 and button power | 3V3, GND |
| Matrix power | VIN, GND |