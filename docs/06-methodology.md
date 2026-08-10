# 6. Methodology

> Chapter 6 of the MHB4448 final report, *Design and Development of Warehouse Robot*.

## 6.1 Block Diagram

### Circuit 1

<div align="center">
<img src="figures/fig-5.5.1-arduino-circuit.jpg" alt="Arduino Mega circuit" width="560">
</div>

```mermaid
flowchart TD
    US1["US<br/>ultrasonic"] --> MEGA
    US2["US<br/>ultrasonic"] --> MEGA
    US3["US<br/>ultrasonic"] --> MEGA
    RFID["RFID<br/>SENSOR"] --> MEGA["ARDUINO MEGA"]
    MEGA --> L298N["L298N<br/>MOTOR DRIVER"]
    L298N --> DC1["DC<br/>MOTOR"]
    L298N --> DC2["DC<br/>MOTOR"]
    PWR["POWER<br/>SUPPLY"] --> L298N

    style MEGA fill:#00979D,stroke:#005c61,color:#fff
    style L298N fill:#c0392b,stroke:#7b241c,color:#fff
    style PWR fill:#f39c12,stroke:#b9770e,color:#fff
```

*Fig. 6.1.1 — Block diagram of Arduino Mega*

**Components are briefly described below:**

| Component | Role |
|---|---|
| **U S** — ultrasonic sensor | Used to detect obstacles |
| **Arduino Mega** | Microcontroller of this circuit, which controls and powers all sensors |
| **RFID sensor** | To identify tag data and send it to the Arduino Mega |
| **L298N** | Which powers the motors and the Arduino Mega |

---

### Circuit 2

<div align="center">
<img src="figures/fig-5.5.2-esp8266-circuit.png" alt="ESP8266 circuit" width="560">
</div>

```mermaid
flowchart TD
    GPS["GPS<br/>MODULE"] --> ESP["ESP8266"]
    FORCE["FORCE<br/>SENSOR"] --> ESP
    ESP --> BUZZ["BUZZER"]
    PWR["POWER<br/>SUPPLY"] --> ESP

    style ESP fill:#E7352C,stroke:#a02622,color:#fff
    style PWR fill:#f39c12,stroke:#b9770e,color:#fff
```

*Fig. 6.1.2 — Block diagram of ESP8266*

**Components are briefly described below:**

| Component | Role |
|---|---|
| **ESP8266** | Microcontroller of this circuit, which controls and powers the sensors |
| **GPS module** | Which gets connected to satellites and gives latitude and longitude data to the ESP8266 |
| **Force sensor** | Which sends the weight of the object placed on the delivery robot |
| **Buzzer** | Which alarms when there is theft detection, controlled by the ESP8266 |

---

## 6.2 Flowchart

The two circuits run as **two concurrent flows** that converge on a single continuing cycle.

```mermaid
flowchart TB
    subgraph LEFT ["Circuit 1 — Navigation"]
        direction TB
        A([start]) --> B[Initialise components]
        B --> C[Scan RFID tag]
        C --> D[Arrive at target location]
        D --> E[Determine target location]
        E --> F[Move towards target location]
        F --> G[Obstacle detection]
        G --> H[Waiting till obstacle is removed]
        H --> I[Detects removed obstacle and starts moving]
        I --> J[Continue moving towards destination]
        J --> K[Reaches destination]
    end

    subgraph RIGHT ["Circuit 2 — Telemetry"]
        direction TB
        L([ESP8266 turned on and connected to WIFI]) --> M[An IP is obtained]
        M --> N[GPS Module and force sensor data<br/>is transferred into generated IP]
        N --> O[Transferred data appears on website]
        O --> P[Website is refreshed for every 5 seconds<br/>so that the data is monitored]
        P --> Q[When force value drops below 800<br/>pop up is displayed on website]
        Q --> R[Package is checked by locating the<br/>robot via GPS coordinates]
        R --> S[Package is retrieved]
    end

    K --> CYCLE([Cycle continuous])
    S --> CYCLE

    style A fill:#27ae60,stroke:#1e8449,color:#fff
    style L fill:#27ae60,stroke:#1e8449,color:#fff
    style CYCLE fill:#8e44ad,stroke:#5b2c6f,color:#fff
```

This reproduces the report's flowchart (p. 29) box-for-box, in the original's own top-to-bottom order.

### Navigation flow (left column)

| # | Step |
|---|---|
| 1 | start |
| 2 | Initialise components |
| 3 | Scan RFID tag |
| 4 | Arrive at target location |
| 5 | Determine target location |
| 6 | Move towards target location |
| 7 | Obstacle detection |
| 8 | Waiting till obstacle is removed |
| 9 | Detects removed obstacle and starts moving |
| 10 | Continue moving towards destination |
| 11 | Reaches destination |

> ⚠️ I think I swapped steps 4 and 5 by mistake in the original — a robot can't arrive before it's determined where to go, and the firmware does it the other way around. See [E-06 in the errata](errata.md#-e-06--flowchart-transposition-arrive-precedes-determine).

### Telemetry flow (right column)

| # | Step |
|---|---|
| 1 | ESP8266 turned on and connected to WIFI |
| 2 | An IP is obtained |
| 3 | GPS module and force sensor data is transferred into generated IP |
| 4 | Transferred data appears on website |
| 5 | Website is refreshed for every 5 seconds so that the data is monitored |
| 6 | When force value drops below 800, pop-up is displayed on website |
| 7 | Package is checked by locating the robot via GPS coordinates |
| 8 | Package is retrieved |

Both flows terminate in **Cycle continuous**.

---

**Previous:** [← 5. Hardware Development](05-circuit-design.md) · **Next:** [7. Results →](07-results.md)
