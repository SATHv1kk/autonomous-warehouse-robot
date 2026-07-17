# Pinout Reference

Complete pin map for both circuits, cross-checked against the report body, Table 1, and the two firmware sketches.

---

## Circuit 1 — Arduino Mega 2560

### MFRC522 RFID Reader → Arduino Mega

*Table 1 in the report ([§5.5.1](../docs/05-circuit-design.md#551-arduino-mega-circuit))*

| RFID sensor | Arduino Mega | Firmware |
|---|---|---|
| SDA | `10` | `#define SS_PIN 10` |
| SCK | `D52` | SPI hardware SCK |
| MOSI | `D51` | SPI hardware MOSI |
| MISO | `D50` | SPI hardware MISO |
| IRQ | N/A | unused |
| GND | GND | — |
| RST | `D9` | `#define RST_PIN 9` |

> The Mega's hardware SPI lives on 50/51/52, which is why SCK/MOSI/MISO land there. Only SS and RST are software-selectable, and both match the sketch. **VCC must go to 3.3 V**, not 5 V.

### Ultrasonic sensors → Arduino Mega

| Sensor | Position | Trig | Echo | Firmware |
|---|---|---|---|---|
| Ultrasonic 1 | front-left | `A0` | `A1` | `trigPin1` / `echoPin1` |
| Ultrasonic 2 | middle | `A2` | `A3` | `trigPin2` / `echoPin2` |
| Ultrasonic 3 | front-right | `A4` | `A5` | `trigPin3` / `echoPin3` |

All three run from the **5 V DC** rail. A0–A5 are used here as **digital** I/O — valid on the Mega, since analog pins double as digital pins.

Placement is per [§3.1.4](../docs/03-hardware-and-software.md#314-ultrasonic-sensor): *"the front left end and front right end and in the middle of the robot"*.

### L298N Motor Driver → Arduino Mega

| L298N | Arduino Mega | Firmware |
|---|---|---|
| IN1 | `7` | `int in1=7;` |
| IN2 | `6` | `int in2=6;` |
| IN3 | `5` | `int in3=5;` |
| IN4 | `4` | `int in4=4;` |
| 12 V | Battery + | — |
| GND | Common ground | — |
| 5 V out | Arduino VIN / 5 V, HC-SR04 VCC | — |

> The report calls 4–7 "analog pins" — they are digital. The wiring is right, the wording isn't ([E-11](../docs/errata.md#-e-11--analog-pins-used-to-describe-digital-pins)).

### Drive truth table

As implemented in the four direction functions:

| Motion | IN1 | IN2 | IN3 | IN4 | Serial |
|---|---|---|---|---|---|
| **Forward** | LOW | HIGH | HIGH | LOW | `FOR` |
| **Backward** | HIGH | LOW | LOW | HIGH | `BACK` |
| **Right turn** | HIGH | LOW | HIGH | LOW | `RIGHT` |
| **Left turn** | LOW | HIGH | LOW | HIGH | `LEFT` |
| **Stop** | LOW | LOW | LOW | LOW | `STop` |

Forward and backward drive the two channels in opposition; the turns drive both channels the same way, producing a differential (skid-steer) rotation.

---

## Circuit 2 — ESP8266 (NodeMCU)

| Component | Pin | GPIO | Firmware |
|---|---|---|---|
| GPS RX | `D1` | GPIO5 | `SoftwareSerial ss(4, 5);` — TX arg |
| GPS TX | `D2` | GPIO4 | `SoftwareSerial ss(4, 5);` — RX arg |
| Force sensor | `A0` | ADC0 | `int forceSensorPin = A0;` |
| Buzzer | `D0` | GPIO16 | `int buzPin = 16;` |
| GPS VCC, FSR VCC | `3V` | — | 3 V rail from the module |

> `SoftwareSerial ss(rxPin, txPin)` is declared as `ss(4, 5)` — so the ESP8266 **receives** on GPIO4 (D2) and **transmits** on GPIO5 (D1). Cross-connect: **GPS TX → D2**, **GPS RX → D1**. This matches [§5.5.2](../docs/05-circuit-design.md#552-esp8266-circuit).

The force sensor forms a divider with a **10 kΩ pull-down** to ground; the junction feeds A0. The buzzer on D0 was added after the circuit diagram was drawn and so does not appear in [Fig 5.2](../docs/figures/fig-5.2-circuit-2.png).

### NodeMCU pin label reference

| Label | GPIO | Note |
|---|---|---|
| D0 | 16 | no interrupt/PWM; used for buzzer |
| D1 | 5 | GPS RX |
| D2 | 4 | GPS TX |
| A0 | ADC0 | 0–1.0 V at the chip; NodeMCU boards add a divider for 0–3.3 V |

---

## Serial baud rates

| Interface | Baud | Set by |
|---|---|---|
| Arduino Mega ↔ Serial Monitor | `9600` | `Serial.begin(9600);` |
| ESP8266 ↔ Serial Monitor | `115200` | `Serial.begin(115200);` |
| ESP8266 ↔ GPS module | `9600` | `ss.begin(9600);` |

---

## Cross-check summary

Every pin assignment in the firmware was verified against the report body and Table 1:

| Claim | Report | Firmware | Match |
|---|---|---|---|
| RFID SDA → 10 | Table 1 | `SS_PIN 10` | ✅ |
| RFID RST → D9 | Table 1 | `RST_PIN 9` | ✅ |
| RFID SCK/MOSI/MISO → 52/51/50 | Table 1 | hardware SPI | ✅ |
| Ultrasonic → A0–A5 | §5.5.1 | `A0`–`A5` | ✅ |
| L298N IN1–IN4 → 7/6/5/4 | §5.5.1 | `7`/`6`/`5`/`4` | ✅ |
| GPS → D1, D2 | §5.5.2 | `ss(4, 5)` = D2, D1 | ✅ |
| Force sensor → A0 | §5.5.2 | `A0` | ✅ |
| Buzzer → D0 | §5.5.2 | `buzPin = 16` = D0 | ✅ |

No pin-level discrepancies were found between the report and the submitted firmware.
