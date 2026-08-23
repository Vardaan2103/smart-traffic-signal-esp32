// Wi-Fi beacon credentials this vehicle-mounted board broadcasts.
// The ESP32 signal controller (../ESP32_TrafficSignalController) must be
// configured with matching values in its own config.h.

#ifndef CONFIG_H
#define CONFIG_H

const char* AP_SSID = "MyESP8266AP";
const char* AP_PASSWORD = "password123";

#endif
