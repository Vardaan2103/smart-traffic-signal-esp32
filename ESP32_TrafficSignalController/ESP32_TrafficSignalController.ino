/*
  ESP32 Traffic Signal Controller — Emergency Vehicle Priority
  --------------------------------------------------------------
  Installed at the traffic signal. Drives a standard 3-light signal
  (red/yellow/green LEDs) and holds it green while an approaching
  ambulance/emergency vehicle is detected nearby, via Wi-Fi connectivity
  to a beacon chip fitted in that vehicle (see ../ESP8266_VehicleBeacon):

    - Beacon in range, strong signal  -> hold GREEN (clear the way for
      the emergency vehicle to pass through)
    - Beacon out of range / disconnected -> run the standard timed cycle
      (yellow -> red -> red+yellow -> green) as normal operation, while
      continuously scanning for the beacon again in the background

  Proof-of-concept only: detection here is just Wi-Fi signal strength to
  a known SSID/password, with no vehicle authentication. A real
  deployment would need cryptographic vehicle identification so an
  unauthorized device can't trigger priority green.

  Wiring:
    RED LED    -> GPIO 22 (through a current-limiting resistor, ~220ohm)
    YELLOW LED -> GPIO 23 (through a current-limiting resistor, ~220ohm)
    GREEN LED  -> GPIO 21 (through a current-limiting resistor, ~220ohm)
    All LED cathodes -> GND

  See config.h to set your Wi-Fi SSID/password before flashing.
*/

#include <WiFi.h>
#include "config.h"

const int PIN_RED = 22;
const int PIN_YELLOW = 23;
const int PIN_GREEN = 21;

// True while the emergency vehicle's beacon is detected in range.
bool isVehicleDetected = false;

void setLights(bool red, bool yellow, bool green) {
  digitalWrite(PIN_RED, red ? HIGH : LOW);
  digitalWrite(PIN_YELLOW, yellow ? HIGH : LOW);
  digitalWrite(PIN_GREEN, green ? HIGH : LOW);
}

void runFallbackCycle() {
  // Standard traffic light sequence, used whenever no emergency vehicle
  // beacon is currently detected -- this is the signal's normal operation.
  setLights(false, true, false);   // yellow
  delay(3000);

  setLights(true, false, false);   // red
  delay(5000);

  setLights(true, true, false);    // red + yellow (about to go)
  delay(2000);

  setLights(false, false, true);   // green
  delay(3000);
}

void setup() {
  Serial.begin(115200);

  pinMode(PIN_RED, OUTPUT);
  pinMode(PIN_YELLOW, OUTPUT);
  pinMode(PIN_GREEN, OUTPUT);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.println("Scanning for emergency vehicle beacon...");
}

void loop() {
  int rssi = WiFi.RSSI();
  Serial.print("RSSI: ");
  Serial.println(rssi);

  // Just detected the emergency vehicle's beacon nearby with a strong
  // signal -> hold green so it can pass through.
  // (If signal weakens later while still technically connected, we
  // deliberately don't re-trigger anything here — only the vehicle fully
  // leaving range below causes normal operation to resume.)
  if (!isVehicleDetected && WiFi.status() == WL_CONNECTED && rssi > RSSI_STRONG_THRESHOLD) {
    isVehicleDetected = true;
    Serial.println("Emergency vehicle beacon detected -- holding green");
    Serial.print("Beacon IP address: ");
    Serial.println(WiFi.localIP());
    setLights(false, false, true);  // hold green
  }

  if (WiFi.status() != WL_CONNECTED) {
    if (isVehicleDetected) {
      isVehicleDetected = false;
      Serial.println("Emergency vehicle out of range — resuming normal operation");
      delay(5000);  // brief pause before attempting to reconnect
      WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
      Serial.println("Scanning for emergency vehicle beacon...");
    }
    runFallbackCycle();
  }
}
