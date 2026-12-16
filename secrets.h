// Wi-Fi and password settings. Kept out of the main sketch so the .ino can be shared
// without leaking anything. Fill these in before uploading to the arm.
#pragma once

// Your home Wi-Fi (must be 2.4 GHz: the ESP32 can't join 5 GHz networks).
// Leave WIFI_SSID empty ("") to always use the arm's own hotspot below.
#define WIFI_SSID     "YOUR_WIFI_NAME"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"

// Hotspot the arm creates when it can't reach the Wi-Fi above.
// WPA2 needs a password of at least 8 characters. Change it!
#define AP_SSID       "TPArm"
#define AP_PASSWORD   "password"

// Password for uploading new code over Wi-Fi (upload.ps1 sends it).
// Wi-Fi uploads stay switched off until you change this.
#define OTA_PASSWORD  "CHANGE_ME"
