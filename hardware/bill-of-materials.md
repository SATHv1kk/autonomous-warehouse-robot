# Bill of Materials

Every component specified in the MHB4448 report, with the electrical parameters the report gives for each. Quantities reflect the final integrated build ([Fig 7.5](../docs/figures/fig-7.5-complete-hardware-model.jpg)).

## Electronics

| # | Component | Specification (as reported) | Qty | Ref |
|---|---|---|---|---|
| 1 | **Arduino Mega 2560 R3** | ATmega2560 · 5 V operating · 6–20 V input · 54 digital I/O (15 PWM) · 16 analog in · 4 UART · 16 MHz | 1 | [§3.1.1](../docs/03-hardware-and-software.md#311-arduino-mega-2560-r3) |
| 2 | **L298N Motor Driver** | up to 46 V · up to 4 A total DC current | 1 | [§3.1.2](../docs/03-hardware-and-software.md#312-l298n-motor-driver) |
| 3 | **DC Motor** | 400 RPM · 6–12 V | 4 | [§3.1.3](../docs/03-hardware-and-software.md#313-dc-motor) |
| 4 | **HC-SR04 Ultrasonic Sensor** | 5 V DC · < 2 mA | 3 | [§3.1.4](../docs/03-hardware-and-software.md#314-ultrasonic-sensor) |
| 5 | **GY-GPS6MV2 GPS Module** | u-blox NEO-6M receiver + ceramic patch antenna · 9600 baud | 1 | [§3.1.5](../docs/03-hardware-and-software.md#315-gps-sensor) |
| 6 | **Force Sensing Resistor (FSR)** | resistor divider with 10 kΩ pull-down · 0–1024 ADC range | 1 | [§3.1.6](../docs/03-hardware-and-software.md#316-force-sensor) |
| 7 | **MFRC522 RFID Reader** | Mifare RC522 · 13.56 MHz · SPI | 1 | [§3.1.7](../docs/03-hardware-and-software.md#317-rfid-reader) |
| 8 | **RFID Tags** | 13.56 MHz · two distinct UIDs, one per destination | 2 | [§5.3](../docs/05-circuit-design.md#53-sample-prototype) |
| 9 | **ESP8266 (NodeMCU)** | Wi-Fi MCU · 3 V rail out to GPS + FSR | 1 | [§3.1.8](../docs/03-hardware-and-software.md#318-esp8266) |
| 10 | **Buzzer** | piezo / electromechanical | 1 | [§3.1.9](../docs/03-hardware-and-software.md#319-buzzer) |
| 11 | **Battery** | 12 V | 1 | [§4.4](../docs/04-development-stages.md#44-integration-stage) |
| 12 | **Resistor** | 10 kΩ (FSR pull-down) | 1 | [Fig 5.2](../docs/figures/fig-5.2-circuit-2.png) |

## Mechanical & assembly

| # | Item | Notes |
|---|---|---|
| 13 | Chassis — ply base | Carries drive motors, L298N, Arduino Mega |
| 14 | Chassis — acrylic upper deck | Carries RFID reader, NodeMCU, payload bay |
| 15 | Standoffs / threaded rod | Two-tier separation |
| 16 | Wheels | 4, matched to the 400 RPM motors |
| 17 | Breadboards | 2 — one per circuit |
| 18 | Jumper wires | M-M and M-F |

## Power architecture

The 12 V battery feeds the **L298N**, which serves as the power distribution point. It drives the motors directly at 12 V and steps down to **5 V DC** for the Arduino Mega and the three ultrasonic sensors. The ESP8266 in turn supplies **3 V** to the GPS module and the force sensor from its own regulator.

```mermaid
flowchart LR
    BAT["🔋 12 V Battery"] --> L298N["L298N"]
    L298N -->|12 V| MOTORS["4× DC Motor<br/>400 RPM"]
    L298N -->|5 V| MEGA["Arduino Mega"]
    L298N -->|5 V| US["3× HC-SR04"]
    L298N -->|5 V| ESP["ESP8266"]
    ESP -->|3 V| GPS["GPS Module"]
    ESP -->|3 V| FSR["Force Sensor"]
    MEGA -->|3.3 V| RFID["MFRC522"]
    ESP --> BUZZ["Buzzer"]

    style BAT fill:#f39c12,stroke:#b9770e,color:#fff
    style L298N fill:#c0392b,stroke:#7b241c,color:#fff
    style MEGA fill:#00979D,stroke:#005c61,color:#fff
    style ESP fill:#E7352C,stroke:#a02622,color:#fff
```

> The report states both modules "get operated at 5V which gets from Motor driver which steps down to 5V voltage from 12 V battery" ([§5.5](../docs/05-circuit-design.md#55-final-hardware-integration)). Note that the MFRC522 is a **3.3 V** part — power it from the Mega's 3.3 V pin, not 5 V, or you will damage it. Its logic inputs are 5 V-tolerant, which is why the direct SPI connection to the Mega works.

## Notes on sourcing

- The **MFRC522** ships in a kit with one card and one keyfob tag — that supplies both destinations used here.
- The **NEO-6M** needs an unobstructed view of the sky. Cold-start time to first fix is typically **several minutes**; the module's on-board LED blinks once locked.
- **FSRs are not load cells.** They give a repeatable but non-linear pressure reading, not a calibrated weight. The `/102.4` scaling in the firmware maps the ADC range onto the 10 kg span linearly, which is an approximation — see [E-01](../docs/errata.md#-e-01--the-theft-alarm-always-fires). For true weight measurement, use a load cell with an HX711 amplifier.
- The **L298N** drops roughly 1.4–2 V across its output stage, so 12 V in yields ~10 V at the motors. Its on-board 5 V regulator should only be relied on when the motor supply is under ~12 V.
