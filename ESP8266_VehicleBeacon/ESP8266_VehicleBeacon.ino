/*
  ESP8266 Vehicle Beacon — Emergency Vehicle Priority
  ------------------------------------------------------
  Installed in the emergency vehicle. Broadcasts a Wi-Fi access point
  acting as the vehicle's presence beacon, which the ESP32 traffic
  signal controller (see ../ESP32_TrafficSignalController) scans for.
  Also runs a minimal web server showing the beacon's status.

  This board doesn't control any lights itself — it's the beacon the
  signal watches for. As long as the ESP32 detects a strong connection
  to this beacon, the traffic signal holds green for the vehicle to
  pass through; once the vehicle drives out of range, the ESP32 falls
  back to its normal timed light cycle.

  See config.h to set the beacon's SSID/password before flashing.
*/

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include "config.h"

ESP8266WebServer server(80);

void handleRoot() {
  String html = "<html><body>";
  html += "<h1>Emergency Vehicle Beacon</h1>";
  html += "<p>SSID: " + String(AP_SSID) + "</p>";
  html += "</body></html>";

  server.send(200, "text/html", html);
}

void setup() {
  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASSWORD);

  Serial.begin(115200);
  Serial.println();
  Serial.print("Vehicle beacon SSID: ");
  Serial.println(AP_SSID);
  Serial.print("IP address: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.begin();
}

void loop() {
  server.handleClient();
}
