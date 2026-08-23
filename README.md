# Smart Traffic Signal — Emergency Vehicle Priority (ESP32 + ESP8266)

A two-board IoT system that gives ambulances and other emergency vehicles a clear path through an intersection: a traffic signal holds green while an approaching emergency vehicle is nearby, and returns to normal timed cycling once it has passed.

The emergency vehicle carries a small ESP8266 chip that acts as its "presence beacon." As the vehicle approaches the intersection, the traffic signal's ESP32 controller detects a strong Wi-Fi connection to that beacon and holds green — no manual override, radio dispatch, or human intervention needed. Once the vehicle passes and the connection weakens or drops, the signal resumes its standard red -> yellow -> green cycle automatically.

## How it works

Two boards, two roles:

| Board | Role |
|---|---|
| **ESP8266** (`ESP8266_VehicleBeacon/`) | Mounted in/on the emergency vehicle. Broadcasts a Wi-Fi access point acting as a presence beacon, and runs a minimal web server showing its status |
| **ESP32** (`ESP32_TrafficSignalController/`) | Mounted at the traffic signal. Continuously scans for the vehicle's beacon, drives 3 LEDs (red/yellow/green), and decides behavior based on connection strength |

**Behavior:**
- Emergency vehicle's beacon detected nearby (RSSI above threshold) -> hold **green**, clearing the way through the intersection
- Vehicle out of range / beacon not detected -> run the standard timed cycle (yellow -> red -> red+yellow -> green), while continuously scanning for the next approaching vehicle

Connection strength (RSSI) is used as a simple proxy for physical proximity -- the closer the vehicle, the stronger the signal, without needing GPS, cameras, or manual coordination with dispatch.

## Hardware

- 1x ESP32 dev board -- mounted at the traffic signal
- 1x ESP8266 dev board (e.g. NodeMCU) -- mounted in/on the emergency vehicle
- 3x LEDs (red, yellow, green) -- simulating the traffic signal
- 3x current-limiting resistors (~220ohm)
- Breadboard + jumper wires

## Wiring (ESP32 -- traffic signal side)

| LED | GPIO |
|---|---|
| Red | 22 |
| Yellow | 23 |
| Green | 21 |

All LED cathodes -> GND (through their resistors).

## Setup

1. Install the Arduino IDE, plus board support for both **ESP32** and **ESP8266** (Boards Manager -> search each name)
2. Open `ESP8266_VehicleBeacon/ESP8266_VehicleBeacon.ino` (the vehicle-side beacon), edit `config.h` if you want a different SSID/password, then flash it to your ESP8266
3. Open `ESP32_TrafficSignalController/ESP32_TrafficSignalController.ino` (the signal-side controller), make sure `config.h` matches the SSID/password you set above, then flash it to your ESP32
4. Wire up the LEDs per the table above
5. Power both boards -- the ESP32 should detect the vehicle's beacon and hold green; move the ESP8266 out of range (or power it off) to watch the signal fall back to its normal cycle

Visiting the ESP8266's IP address (printed to Serial Monitor at 115200 baud on boot) in a browser shows a simple status page.

## Project structure

```
smart-traffic-signal-esp32/
├── ESP32_TrafficSignalController/    # Signal-side: detects the vehicle, drives the lights
│   ├── ESP32_TrafficSignalController.ino
│   └── config.h                      # Wi-Fi credentials + RSSI threshold
├── ESP8266_VehicleBeacon/              # Vehicle-side: broadcasts the presence beacon
│   ├── ESP8266_VehicleBeacon.ino
│   └── config.h                      # Beacon SSID/password
└── README.md
```

Each sketch's Wi-Fi credentials live in its own `config.h` rather than inline in the logic -- makes it a one-file edit to point at a different network without touching the actual control code.

## Notes

- This was tested on real hardware during development, but the version in this repo was reorganized/documented afterward without re-flashing to physical boards -- logic was preserved exactly from the working version, only naming, structure, comments, and one cosmetic display bug (see below) were changed.
- Fixed: the beacon's status page previously called `WiFi.SSID()` to display its own network name, which actually returns the network a board is connected *to* as a station (not what it's broadcasting as an AP) -- would likely show blank. Now displays the known SSID directly.
- The default credentials in both `config.h` files are placeholders -- change them before use, especially if this will be powered on anywhere near other Wi-Fi networks.
- RSSI-based proximity detection is a proof-of-concept simplification. It has real limitations for production use (signal strength is affected by obstacles, other RF interference, and doesn't distinguish one emergency vehicle's beacon from another) -- see next steps below.

## Possible next steps

- Replace RSSI-threshold proximity with a proper handshake/authentication protocol, so the signal only responds to authorized emergency-vehicle beacons, not any strong nearby Wi-Fi signal
- Add unique vehicle IDs so a signal can log which specific vehicle triggered a priority pass (useful for post-incident review)
- Support multiple approaching vehicles / multiple intersections reporting to a central traffic-management system
- Add a pedestrian button + pedestrian light phase for normal (non-priority) operation
- Log priority-pass events to the ESP8266's web page or a backend service in real time
