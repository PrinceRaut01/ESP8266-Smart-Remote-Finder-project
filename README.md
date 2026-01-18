# ESP8266 Smart Remote Finder

A Wi‑Fi based remote locator built using ESP8266. The device creates its own Access Point and hosts a responsive web dashboard to control an onboard LED and buzzer. Additionally, a sound sensor enables double‑clap detection to trigger the buzzer and help locate the device instantly.

# Features

* ESP8266 SoftAP (works without router)
* Web dashboard with live status
* LED modes: ON / OFF / BLINK
* Buzzer control from browser
* Double clap detection to toggle buzzer
* Auto sync UI with device state via JSON API
* Mobile friendly interface

# Hardware Required

* ESP8266 (NodeMCU / Wemos D1 Mini)
* Active Buzzer Module
* Sound Sensor (clap detector)
* LED (optional external)
* Jumper wires

# Pin Configuration

| Device           | Pin |
| ---------------- | --- |
| LED              | D2  |
| Buzzer           | D1  |
| Sound Sensor OUT | D5  |

> Note: Buzzer uses **active‑LOW logic**

# Wi‑Fi Access Point

| Setting  | Value       |
| -------- | ----------- |
| SSID     | hi          |
| Password | 12345678    |
| IP       | 192.168.4.1 |

# Web Interface

The ESP8266 hosts a dashboard with:

* LED control button cycling through ON → BLINK → OFF
* Modern toggle switch for buzzer
* Live status updates every second

# Double Clap Logic

* Sound sensor detects peaks
* If two claps occur within 400ms
* Buzzer toggles ON/OFF automatically

This allows locating the device even without opening the web interface.

# Libraries Used

Install from Arduino IDE:

* ESP8266WiFi
* ESP8266WebServer

# How to Use

1. Upload code to ESP8266
2. Power the board
3. Connect phone/PC to Wi‑Fi: **hi**
4. Open browser → `192.168.4.1`
5. Control LED & buzzer or double clap to find device

# Applications

* Lost remote finder
* Smart alarm locator
* IoT device notifier
* Offline smart gadget

# Author

Prince Raut
