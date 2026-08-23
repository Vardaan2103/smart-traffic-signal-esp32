// Wi-Fi credentials for the ESP8266 vehicle beacon this board scans for.
// Edit these to match your own beacon before flashing.
// Kept in a separate file so credentials never get tangled up with logic.

#ifndef CONFIG_H
#define CONFIG_H

const char* WIFI_SSID = "MyESP8266AP";
const char* WIFI_PASSWORD = "password123";

// RSSI (signal strength) threshold, in dBm, above which the connection is
// considered "strong". Closer to 0 = stronger signal. Typical range is
// -30 (excellent, very close) to -90 (unusable, too far/obstructed).
const int RSSI_STRONG_THRESHOLD = -50;

#endif
