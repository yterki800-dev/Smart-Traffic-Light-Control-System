# Smart Traffic Light Control System

An ESP32-S3 traffic light prototype with countdown displays, emergency-priority buttons and a Wi-Fi web control panel.

University mini-project, Licence 3 Electronics, USTHB (Algeria).

> **Note:** This is an educational prototype. It is not intended for use on real roads.

<p align="center">
  <img src="images/prototype_overview.jpg" alt="Prototype overview" width="600">
</p>

## Features

- Two controlled roads, each with red, yellow and green LEDs
- A one-digit 7-segment countdown display for each road
- Two emergency pushbuttons that give a road immediate green
- Web interface served by the ESP32-S3 over Wi-Fi
- Manual Red, Yellow and Green buttons for each road in the web interface
- Two operating modes: **Sync** and **Independent**
- Adjustable red, yellow and green durations
- Non-blocking timing using `millis()`

## Default Countdown

| Phase  | Display counts |
|--------|----------------|
| Green  | 9 → 3          |
| Yellow | 2 → 0          |
| Red    | 9 → 3          |

## Emergency Priority

Pressing a road's emergency button switches that road to green immediately.

- **Sync mode:** the other road turns red.
- **Independent mode:** the other road is not affected.

<p align="center">
  <img src="images/emergency_button.jpg" alt="Emergency button" width="450">
</p>

### Demo: Countdown and Emergency Buttons

https://github.com/user-attachments/assets/f2d370f1-157b-489e-8428-2671c8bd472e

[Download the hardware demo video](videos/demo_hardware.mp4)


## Web Interface

The ESP32-S3 runs a web server on port 80. Open its IP address in a browser to control the system.

<p align="center">
  <img src="images/web_control.jpg" alt="Web control panel" width="450">
</p>

| Mode        | Behavior                      |
|-------------|-------------------------------|
| Sync        | The two roads are coordinated |
| Independent | Each road runs its own cycle  |

<table align="center">
  <tr>
    <th>Sync mode</th>
    <th>Independent mode</th>
  </tr>
  <tr>
    <td><img src="images/web_sync_mode.jpg" alt="Sync mode" width="350"></td>
    <td><img src="images/web_independent_mode.jpg" alt="Independent mode" width="350"></td>
  </tr>
</table>

### Demo: Web Control in Both Modes

https://github.com/user-attachments/assets/c639f58e-6d98-4aa9-acdc-bb80eee3eed8

[Download the web demo video](videos/demo_web.mp4)

## Hardware

- ESP32-S3 development board
- 6 LEDs (red, yellow, green for each road)
- 2 one-digit 7-segment displays (common anode)
- 2 pushbuttons
- 6 × 330 Ω resistors for the LEDs

See the full [components list and pin mapping](hardware/components.md).

### Circuit Schematic

<p align="center">
  <img src="hardware/circuit_schematic.png" alt="Circuit schematic">
</p>

### Block Diagram

<p align="center">
  <img src="hardware/block_diagram.png" alt="Block diagram">
</p>

### Flowchart

<p align="center">
  <img src="hardware/flowchart.png" alt="Flowchart">
</p>

## Simulation (Wokwi)

The circuit was simulated in Wokwi. The wiring is described in [diagram.json](simulation/diagram.json).

<p align="center">
  <img src="simulation/wokwi_circuit.png" alt="Wokwi circuit">
</p>

<p align="center">
  <img src="simulation/wokwi_running.png" alt="Wokwi simulation running">
</p>

## Getting Started

1. Install the Arduino IDE and the **esp32** board package.
2. Open `src/Smart_Traffic_Light/Smart_Traffic_Light.ino`.
3. In `web_server.ino`, replace `YOUR_WIFI_SSID` and `YOUR_WIFI_PASSWORD` with your 2.4 GHz network details.
4. Select the board **ESP32S3 Dev Module** and upload the code.
5. Open the Serial Monitor at **115200** baud to read the IP address.
6. Open that IP address in a browser on a device connected to the same network.

**Phone connection tip:** you can use your phone's hotspot (2.4 GHz) as the Wi-Fi network. No app is needed: open the ESP32's IP address in the browser.

## What You Can Learn

| Topic                               | Where it is used                        |
|-------------------------------------|-----------------------------------------|
| Non-blocking timing with `millis()` | Countdown and light phases              |
| Button debouncing (50 ms)           | Emergency buttons                       |
| `INPUT_PULLDOWN`                    | Button wiring                           |
| 7-segment bit patterns              | Countdown displays                      |
| Table-driven logic                  | Controlling both roads                  |
| ESP32 web server                    | Control panel                           |
| HTTP API with JSON                  | Communication between browser and board |

## Limitations

- The countdown displays only one digit (0–9).
- An emergency request switches to green immediately, without a yellow phase.
- In Independent mode, both roads can be green at the same time.
- The web interface has no authentication.
- The schematic shows no current-limiting resistors on the 7-segment displays.

## Documentation

- [Project report (PDF)](docs/Smart_Traffic_Light_Control_System_Report.pdf)
- [Project poster (PDF)](docs/Smart_Traffic_Light_Poster.pdf)

## Author

**Terki Yasser**
