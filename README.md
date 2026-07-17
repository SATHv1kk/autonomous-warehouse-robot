<div align="center">

# 🤖 Autonomous Warehouse Robot

**A low-cost, RFID-routed autonomous goods-delivery robot with GPS tracking, ultrasonic obstacle avoidance and IoT theft detection.**

[![License: GPL v3](https://img.shields.io/badge/License-GPLv3-blue.svg)](LICENSE)
[![Platform: Arduino](https://img.shields.io/badge/Platform-Arduino%20Mega%202560-00979D.svg?logo=arduino&logoColor=white)](https://www.arduino.cc/)
[![MCU: ESP8266](https://img.shields.io/badge/MCU-ESP8266-E7352C.svg?logo=espressif&logoColor=white)](https://www.espressif.com/)
[![Build](https://github.com/SATHv1kk/autonomous-warehouse-robot/actions/workflows/build.yml/badge.svg)](https://github.com/SATHv1kk/autonomous-warehouse-robot/actions/workflows/build.yml)
[![Payload](https://img.shields.io/badge/Payload-up%20to%2010%20kg-success.svg)](#-specifications)
[![Status](https://img.shields.io/badge/Status-Prototype%20complete-brightgreen.svg)](#-results)

<img src="docs/figures/fig-7.5-complete-hardware-model.jpg" alt="Completed warehouse robot" width="620">

*The completed prototype — Arduino Mega, three HC-SR04 sensors, MFRC522 RFID reader, NodeMCU ESP8266, GPS and FSR on a two-tier chassis.*

</div>

---

## 📋 Table of Contents

- [Overview](#-overview)
- [Key Features](#-key-features)
- [How It Works](#-how-it-works)
- [System Architecture](#-system-architecture)
- [Specifications](#-specifications)
- [Bill of Materials](#-bill-of-materials)
- [Wiring & Pinout](#-wiring--pinout)
- [Circuit Diagrams](#-circuit-diagrams)
- [Repository Layout](#-repository-layout)
- [Getting Started](#-getting-started)
- [The Dashboard](#-the-dashboard)
- [Results](#-results)
- [Documentation](#-documentation)
- [Known Issues & Errata](#-known-issues--errata)
- [Future Scope](#-future-scope)
- [Citation](#-citation)
- [License](#-license)

---

## 🎯 Overview

Warehouse automation today leans on expensive computer-vision rigs paired with conveyor belts and mechanised arms to identify products and route them to the correct bins and slots. That works, but the cost of entry is steep.

This project takes the opposite approach: **an RFID-routed autonomous delivery robot built for cost and energy efficiency**. Instead of vision, destinations are selected by tapping an RFID tag — each tag encodes its own destination, so the robot can serve as many destinations as you have tags. Three ultrasonic sensors keep it from colliding with anything in its lane, a GPS module reports where it is, and a force sensor under the payload bay detects if the package has been removed — raising a buzzer and flagging the theft on a live web dashboard served straight off the robot.

The result carries **up to 10 kg** and is assembled entirely from commodity, low-power parts.

> Submitted as the MHB4448 final-year project for the B.Tech in Mechatronics, Department of Mechatronics Engineering, **Hindustan Institute of Technology and Science**, Padur, Chennai — May 2023.

**Keywords:** Autonomous Navigation · Warehouse Robot · IoT · Navigation System · Obstacle Avoidance Robot · GPS Robot

---

## ✨ Key Features

| | Feature | Description |
|---|---|---|
| 🏷️ | **RFID destination routing** | Each 13.56 MHz tag maps to its own hard-coded delivery route. Unknown tags are rejected with `Access denied`. |
| 🚧 | **Tri-sensor obstacle avoidance** | Three HC-SR04 sensors (front-left, centre, front-right) halt the drive whenever anything comes within **20 cm**, so the robot holds its lane instead of swerving out of it. |
| 🛰️ | **Live GPS tracking** | A u-blox NEO-6M fix is parsed with TinyGPS++ and pushed to the dashboard with an embedded Google Maps view. |
| ⚖️ | **Payload monitoring** | An FSR under the bay reports package weight, scaled from the 0–1024 ADC range. |
| 🚨 | **Theft detection** | If the payload disappears, the buzzer sounds and the dashboard flips to `Stolen` with a browser alert. |
| 🌐 | **Self-hosted dashboard** | The ESP8266 runs its own web server — no cloud, no broker, no subscription. Just browse to its IP. |
| 💰 | **Low cost & low power** | Only a handful of drivers and sensors, all running on very little power, off a single 12 V battery. |

---

## ⚙️ How It Works

The robot is deliberately built as **two independent circuits** that run simultaneously and share only the 12 V battery. This keeps the hard-real-time driving loop isolated from the network stack, so a Wi-Fi stall can never delay an obstacle stop.

### Circuit 1 — Navigation (Arduino Mega 2560)

On power-up the Mega waits for a tag. When one is presented, it reads the UID and compares it against the known tags. If the UID matches **and** all three ultrasonic sensors report a clear path (> 20 cm), the robot executes that tag's stored route — a scripted sequence of forward, turn, reverse and stop segments. Along the way, `pause()` re-samples all three sensors between every motion segment and cuts the motors if anything comes within 20 cm. On arrival it holds for its delay, then retraces its path to the home position, and the cycle repeats.

| Tag UID | Route | Serial output |
|---|---|---|
| `63 64 5F A0` | Forward → **Right** → Forward → Back → Left → Back | `Authorized access RD` |
| `90 52 CB 50` | Forward → **Left** → Forward → Back → Right → Back | `Authorized access LD` |
| *anything else* | — | ` Access denied` |

### Circuit 2 — Telemetry (ESP8266)

The NodeMCU joins Wi-Fi, obtains an IP and starts a web server on port 80. It powers the GPS module and force sensor from its 3V rail. Once the GPS gets a satellite fix, latitude and longitude flow to the dashboard; the FSR reading is divided by 102.4 to convert the 0–1024 ADC range into kilograms across the 10 kg span. If the payload reading falls through the threshold, the buzzer fires and the page shows a `Package Stolen` pop-up.

---

## 🏗️ System Architecture

### Circuit 1 — Navigation

```mermaid
flowchart TD
    US1["🔊 Ultrasonic<br/>front-left"] --> MEGA
    US2["🔊 Ultrasonic<br/>centre"] --> MEGA
    US3["🔊 Ultrasonic<br/>front-right"] --> MEGA
    RFID["🏷️ RFID Sensor<br/>MFRC522"] --> MEGA["🧠 ARDUINO MEGA<br/>ATmega2560"]
    MEGA --> L298N["⚡ L298N<br/>Motor Driver"]
    L298N --> M1["⚙️ DC Motor"]
    L298N --> M2["⚙️ DC Motor"]
    PWR["🔋 Power Supply<br/>12 V"] --> L298N
    L298N -.->|5 V| MEGA

    style MEGA fill:#00979D,stroke:#005c61,color:#fff
    style L298N fill:#c0392b,stroke:#7b241c,color:#fff
    style PWR fill:#f39c12,stroke:#b9770e,color:#fff
```

### Circuit 2 — Telemetry

```mermaid
flowchart TD
    GPS["🛰️ GPS Module<br/>NEO-6M"] --> ESP["📶 ESP8266<br/>NodeMCU"]
    FORCE["⚖️ Force Sensor<br/>FSR"] --> ESP
    ESP --> BUZZ["🔔 Buzzer"]
    ESP --> WEB["🌐 Web Server<br/>:80"]
    PWR["🔋 Power Supply<br/>12 V"] --> ESP
    ESP -.->|3 V| GPS
    ESP -.->|3 V| FORCE

    style ESP fill:#E7352C,stroke:#a02622,color:#fff
    style WEB fill:#2980b9,stroke:#1a5276,color:#fff
    style PWR fill:#f39c12,stroke:#b9770e,color:#fff
```

### Operating Flow

Both loops run concurrently and converge on a single cycle.

```mermaid
flowchart TB
    subgraph NAV ["🧭 Circuit 1 — Navigation"]
        A([Start]) --> B[Initialise components]
        B --> C[Scan RFID tag]
        C --> D[Arrive at target location]
        D --> E[Determine target location]
        E --> F[Move towards target location]
        F --> G{Obstacle detection}
        G -->|obstacle| H[Waiting till obstacle is removed]
        H --> I[Detects removed obstacle<br/>and starts moving]
        I --> J[Continue moving towards destination]
        G -->|clear| J
        J --> K[Reaches destination]
    end

    subgraph TEL ["📡 Circuit 2 — Telemetry"]
        L([ESP8266 turned on<br/>and connected to WIFI]) --> M[An IP is obtained]
        M --> N[GPS module and force sensor data<br/>is transferred into generated IP]
        N --> O[Transferred data appears on website]
        O --> P[Website is refreshed every 5 seconds<br/>so that the data is monitored]
        P --> Q{Force value<br/>drops below 800}
        Q -->|yes| R[Pop-up is displayed on website]
        R --> S[Package is checked by locating<br/>the robot via GPS coordinates]
        S --> T[Package is retrieved]
    end

    K --> CYCLE([Cycle continues])
    T --> CYCLE
    Q -->|no| P

    style A fill:#27ae60,stroke:#1e8449,color:#fff
    style L fill:#27ae60,stroke:#1e8449,color:#fff
    style CYCLE fill:#8e44ad,stroke:#5b2c6f,color:#fff
    style Q fill:#e74c3c,stroke:#a93226,color:#fff
    style G fill:#e67e22,stroke:#a04000,color:#fff
```

> **Note** — the flow above reproduces the report's flowchart exactly, including the ordering of *"Arrive at target location"* before *"Determine target location"*. See [errata](docs/errata.md) for why this is almost certainly a transposition in the original.

---

## 📐 Specifications

| Parameter | Value |
|---|---|
| **Payload capacity** | up to **10 kg** |
| **Drive** | 4 × 12 V DC motors @ **400 RPM** (6–12 V) |
| **Obstacle stop distance** | **20 cm** on any of 3 sensors |
| **RFID frequency** | 13.56 MHz |
| **Battery** | 12 V |
| **Logic rail** | 5 V (stepped down from 12 V by the L298N) |
| **Dashboard refresh** | every 10 s in firmware (report body specifies 5 s — see [errata](docs/errata.md)) |
| **Weight scaling** | `analogRead / 102.4` → 0–10 kg across the 0–1024 ADC range |
| **Navigation MCU** | ATmega2560 @ 16 MHz, 54 digital I/O, 16 analog in, 4 UART, 15 PWM |
| **Telemetry MCU** | ESP8266 (NodeMCU 1.0, ESP-12E) with on-board Wi-Fi |

---

## 🛒 Bill of Materials

| # | Component | Spec | Qty |
|---|---|---|---|
| 1 | Arduino Mega 2560 R3 | ATmega2560, 5 V logic, 6–20 V input | 1 |
| 2 | L298N Motor Driver | up to 46 V, 4 A total DC current | 1 |
| 3 | DC Motor | 400 RPM, 6–12 V | 4 |
| 4 | HC-SR04 Ultrasonic Sensor | 5 V DC, < 2 mA | 3 |
| 5 | GY-GPS6MV2 (u-blox NEO-6M) | GPS receiver + ceramic patch antenna | 1 |
| 6 | Force Sensing Resistor (FSR) | with 10 kΩ pull-down | 1 |
| 7 | MFRC522 RFID Reader + tags | 13.56 MHz | 1 + 2 |
| 8 | ESP8266 (NodeMCU) | Wi-Fi MCU | 1 |
| 9 | Buzzer | piezo / electromechanical | 1 |
| 10 | Battery | 12 V | 1 |
| 11 | Chassis, breadboards, jumpers | two-tier, acrylic + ply | — |

Full annotated BOM with datasheet notes: [`hardware/bill-of-materials.md`](hardware/bill-of-materials.md)

---

## 🔌 Wiring & Pinout

### MFRC522 RFID → Arduino Mega

*(Table 1 in the report)*

| RFID sensor | Arduino Mega |
|---|---|
| SDA | 10 |
| SCK | D52 |
| MOSI | D51 |
| MISO | D50 |
| IRQ | N/A |
| GND | GND |
| RST | D9 |

### Ultrasonic sensors → Arduino Mega

| Sensor | Trig | Echo |
|---|---|---|
| Ultrasonic 1 | A0 | A1 |
| Ultrasonic 2 | A2 | A3 |
| Ultrasonic 3 | A4 | A5 |

All three run from the 5 V DC rail.

### L298N → Arduino Mega

| L298N | Arduino Mega |
|---|---|
| IN1 | 7 |
| IN2 | 6 |
| IN3 | 5 |
| IN4 | 4 |

The L298N takes 12 V directly and supplies 5 V DC to the Arduino board and the ultrasonic sensors.

### Circuit 2 → ESP8266

| Component | ESP8266 pin | GPIO |
|---|---|---|
| GPS RX | D1 | GPIO5 |
| GPS TX | D2 | GPIO4 |
| Force sensor | A0 | ADC0 |
| Buzzer | D0 | GPIO16 |

Complete pin map with rationale: [`hardware/pinout.md`](hardware/pinout.md)

---

## 🔧 Circuit Diagrams

<div align="center">

**Circuit 1 — Arduino Mega, RFID, 3× HC-SR04, L298N, DC motors**

<img src="docs/figures/fig-5.1-circuit-1.png" alt="Circuit 1" width="720">

**Circuit 2 — ESP8266, GPS module, force sensor**

<img src="docs/figures/fig-5.2-circuit-2.png" alt="Circuit 2" width="720">

</div>

Both were designed and simulated in **Circuits.io**. Tinkercad and Proteus Design Suite were both attempted first and abandoned — neither had the components and libraries this build needed. Circuits.io also emits firmware you can carry straight into the Arduino IDE.

---

## 📁 Repository Layout

```
autonomous-warehouse-robot/
├── firmware/
│   ├── arduino_mega_navigation/     # Circuit 1 — RFID routing, obstacle avoidance, drive
│   │   └── arduino_mega_navigation.ino
│   └── esp8266_telemetry/           # Circuit 2 — GPS, FSR, buzzer, web dashboard
│       └── esp8266_telemetry.ino
├── hardware/
│   ├── bill-of-materials.md         # Annotated BOM
│   └── pinout.md                    # Complete pin map
├── docs/
│   ├── 01-introduction.md           # Existing vs. proposed system, objective, applications
│   ├── 02-literature-survey.md      # 8 surveyed papers + summary
│   ├── 03-hardware-and-software.md  # Every component and tool, as specified
│   ├── 04-development-stages.md     # Research → primary → intermediate → integration
│   ├── 05-circuit-design.md         # Circuit design and final hardware integration
│   ├── 06-methodology.md            # Block diagrams and flowchart
│   ├── 07-results.md                # Measured outcomes with screenshots
│   ├── 08-conclusion-and-future-scope.md
│   ├── errata.md                    # ⚠️ Known bugs & report inconsistencies
│   ├── references.md                # All 20 references
│   └── figures/                     # 28 figures extracted from the report
├── .github/                         # CI, issue templates, PR template
├── CITATION.cff
├── CONTRIBUTING.md
├── CODE_OF_CONDUCT.md
├── SECURITY.md
├── CHANGELOG.md
└── LICENSE                          # GNU GPL v3
```

---

## 🚀 Getting Started

### Prerequisites

- [Arduino IDE](https://www.arduino.cc/en/software) 2.x
- **ESP8266 board support** — add this Additional Boards Manager URL, then install *esp8266 by ESP8266 Community*:
  ```
  https://arduino.esp8266.com/stable/package_esp8266com_index.json
  ```
- Libraries (Library Manager):
  | Library | Used by |
  |---|---|
  | `MFRC522` by GithubCommunity | Circuit 1 |
  | `TinyGPS++` by Mikal Hart | Circuit 2 |
  | `SPI`, `SoftwareSerial`, `ESP8266WiFi` | bundled |

### 1. Flash the navigation board

```bash
git clone https://github.com/SATHv1kk/autonomous-warehouse-robot.git
cd autonomous-warehouse-robot
```

Open `firmware/arduino_mega_navigation/arduino_mega_navigation.ino`, select **Arduino Mega 2560**, and upload.

### 2. Register your RFID tags

The routes are keyed to the two tags used in this build. Yours will have different UIDs. Open the Serial Monitor at **9600 baud**, present a tag, and read the printed UID:

```
Approximate your card to the reader...
UID White tag : 63 64 5F A0
```

Then substitute your UIDs in the sketch:

```cpp
if (content.substring(1) == "63 64 5F A0" && ...)   // ← right-hand destination
else if (content.substring(1) == "90 52 CB 50" && ...)  // ← left-hand destination
```

> `content.substring(1)` trims the leading space the UID printer emits — keep the comparison string in the same `XX XX XX XX` uppercase form.

### 3. Flash the telemetry board

Open `firmware/esp8266_telemetry/esp8266_telemetry.ino`, select **NodeMCU 1.0 (ESP-12E Module)**, and set your network before uploading:

```cpp
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";
```

> ⚠️ The committed sketch carries the SSID/password exactly as printed in the report (`"BATMAN"` with an empty password). **Change these to your own network.** They are reproduced only to keep this repository faithful to the submitted work.

### 4. Open the dashboard

Open the Serial Monitor at **115200 baud**. Once associated, the board prints its address:

```
Connecting to BATMAN
.....
WiFi connected
Server started
192.168.56.93
```

Browse to that IP on any device on the same network.

> 🛰️ The NEO-6M needs a clear view of the sky and can take **several minutes** for its first fix. Until then latitude and longitude stay blank and the map iframe won't resolve.

---

## 🌐 The Dashboard

The ESP8266 serves a single self-contained page — status, live weight, coordinates, and an embedded Google Maps view of the robot's position, auto-refreshing on a timer.

<div align="center">
<img src="docs/figures/fig-7.1-website.jpg" alt="Warehouse Robot dashboard" width="760">
</div>

| Field | Source |
|---|---|
| **Status** | `Package is Safe`, flipped to `Stolen` by the `alert` flag |
| **Package Weight** | `analogRead(A0) / 102.4` |
| **Latitude / Longitude** | TinyGPS++ at 6 decimal places |
| **Current Location** | Google Maps iframe centred on the fix |

---

## 📊 Results

The prototype was completed and tested end-to-end. All four subsystems worked as intended:

| Outcome | Evidence |
|---|---|
| ✅ Robot navigates to RFID-selected destinations and returns home | [Fig 4.2](docs/figures/fig-4.2-testing-of-the-robot.jpg) |
| ✅ Obstacles within 20 cm halt the drive; robot holds its lane | [§5.3](docs/05-circuit-design.md) |
| ✅ ESP8266 creates a webserver and serves the dashboard | [Fig 7.3](docs/figures/fig-7.3-ip-created-using-esp8266.jpg) |
| ✅ GPS fix resolves and plots on the embedded map | [Fig 7.1](docs/figures/fig-7.1-website.jpg) |
| ✅ FSR reports payload; theft raises buzzer + pop-up | [Fig 7.2](docs/figures/fig-7.2-force-sensor-output.png), [Fig 7.4](docs/figures/fig-7.4-theft-alarm.png) |

**Measured on the test run (15 May 2023):**

| Metric | Value |
|---|---|
| Server IP | `192.168.56.93` |
| Latitude | `12.804564` |
| Longitude | `80.223709` |
| Location | Hindustan Institute of Technology & Science, Padur, Tamil Nadu 603103 |
| FSR analog range | 0 (no pressure) → 252 (light squeeze) |

<div align="center">
<img src="docs/figures/fig-4.2-testing-of-the-robot.jpg" alt="Testing the robot" width="440">
</div>

Full results walkthrough: [`docs/07-results.md`](docs/07-results.md)

---

## 📚 Documentation

Every chapter of the report is reproduced as a navigable document:

| Doc | Contents |
|---|---|
| [01 — Introduction](docs/01-introduction.md) | Existing vs. proposed system, objective, problem statement, applications |
| [02 — Literature Survey](docs/02-literature-survey.md) | 8 surveyed papers with findings, plus the synthesis |
| [03 — Hardware & Software](docs/03-hardware-and-software.md) | Every component and tool, with the figures |
| [04 — Development Stages](docs/04-development-stages.md) | The four-stage process |
| [05 — Circuit Design](docs/05-circuit-design.md) | Circuit design, prototypes, final integration |
| [06 — Methodology](docs/06-methodology.md) | Block diagrams and flowchart |
| [07 — Results](docs/07-results.md) | Outcomes with all result figures |
| [08 — Conclusion & Future Scope](docs/08-conclusion-and-future-scope.md) | Findings and where this goes next |
| [References](docs/references.md) | All 20 references |
| [⚠️ Errata](docs/errata.md) | Known bugs and report inconsistencies |

---

## ⚠️ Known Issues & Errata

This repository preserves the firmware **exactly as submitted** — defects included. Rather than quietly patch them, every known issue is documented in **[`docs/errata.md`](docs/errata.md)** with its evidence and a suggested fix.

The headline ones:

| Severity | Issue |
|---|---|
| 🔴 **Critical** | **The theft alarm always fires.** `forceValue` is divided by 102.4 (yielding 0–10) and then tested against `<= 800` — always true. Both dashboard screenshots in the report show `Status: Stolen`, including [Fig 5.5.4](docs/figures/fig-5.5.4-example-of-website.jpg), which is *captioned* "working normally without alert". |
| 🔴 **Critical** | **`alert` never resets.** Once set to 1 it stays 1 until reboot, so the dashboard can never return to `Package is Safe`. |
| 🟠 **Major** | **Obstacle handling doesn't actually wait.** `pause()` calls `stop()` once, then the caller's fixed `delay(500)` sequence carries on regardless. The report describes waiting until the obstacle clears; the code only stops momentarily. |
| 🟠 **Major** | **A blocked path denies the tag.** The obstacle check gates the tag comparison itself, so presenting a valid tag with an obstacle in view prints `Access denied` instead of waiting. |
| 🟡 **Minor** | **Refresh interval mismatch.** Report body and flowchart both say 5 s; `setInterval(autorefresh, 10000)` is 10 s. |
| 🟡 **Minor** | **Dead code.** Date/time (with the IST offset) is fully computed and never displayed; `val()`, `int a`, and `byte letter` are unused. |

---

## 🔭 Future Scope

- **Stronger AI & autonomy** — adapting to changing warehouse layouts rather than replaying fixed routes.
- **Better sensing** — navigating intricate environments and interacting with items more precisely.
- **Collaborative robotics (cobots)** — safer, more productive human-robot interaction.
- **Autonomous fleet management** — coordination, routing and information-sharing across many robots.
- **IoT integration** — real-time monitoring, data sharing and predictive maintenance.

Detail: [`docs/08-conclusion-and-future-scope.md`](docs/08-conclusion-and-future-scope.md)

---

## 📖 Citation

If you reference this work, please cite it — machine-readable metadata is in [`CITATION.cff`](CITATION.cff).

```bibtex
@mastersthesis{koti2023warehouserobot,
  title        = {Design and Development of Warehouse Robot},
  author       = {Koti, Sathvik},
  school       = {Hindustan Institute of Technology and Science},
  address      = {Padur, Chennai 603 103, India},
  type         = {B.Tech. Project Report (MHB4448)},
  year         = {2023},
  month        = {5},
  note         = {Department of Mechatronics Engineering}
}
```

---

## 🙏 Acknowledgements

Carried out in the **Department of Mechatronics Engineering, Hindustan Institute of Technology and Science**, Padur, under the guidance of **Dr. S. Janakiraman** (Assistant Professor), with thanks to **Dr. RM. Kuppan Chetty** (Associate Professor and Head of Department) and **Dr. S. N. Sridhara** (Vice Chancellor) for their support and for the facilities that made this work possible.

---

## 📄 License

Copyright © 2023 Sathvik Koti.

This program is free software: you can redistribute it and/or modify it under the terms of the **GNU General Public License** as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful, but **WITHOUT ANY WARRANTY**; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the [GNU General Public License](LICENSE) for more details.

---

<div align="center">

**Built with an Arduino, a fistful of sensors, and a 12 V battery.**

⭐ If this helped you build something, consider starring the repo.

</div>
