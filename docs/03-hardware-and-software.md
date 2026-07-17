# 3. Materials and Methods Used

> Chapter 3 of the MHB4448 final report, *Design and Development of Warehouse Robot*.

## 3.1 Hardware Used

This robot's **cost and energy efficiency** is one of its key advantages. Only a small number of drivers and sensors have been used, and they are all capable of running on very little power. The power capacities of every piece of equipment are specified below.

---

### 3.1.1 Arduino Mega 2560 R3

<div align="center">
<img src="figures/fig-3.1-arduino-mega-2560-r3.png" alt="Arduino Mega 2560 R3" width="420">

*Fig. 3.1 — Arduino Mega 2560 R3*
</div>

The Arduino Mega 2560 is the **main development board** for this robot. Based on the ATmega2560 microcontroller, it is one of the bigger and more potent Arduino boards.

| Parameter | Value |
|---|---|
| Operating voltage | 5 V |
| Input voltage (limits) | 6–20 V |
| Digital I/O pins | 54 |
| PWM-capable | 15 of the digital pins |
| Analog inputs | 16 |
| UARTs (hardware serial) | 4 |
| Clock | 16 MHz quartz crystal |

Additional features on the board include a USB port, a power jack, an ICSP header and a reset button.

---

### 3.1.2 L298N Motor Driver

<div align="center">
<img src="figures/fig-3.2-motor-driver.jpg" alt="L298N Motor Driver" width="300">

*Fig. 3.2 — Motor Driver*
</div>

Used to regulate the **PWM** of the robot.

| Parameter | Value |
|---|---|
| Operating voltage | up to 46 V |
| Total DC current | up to 4 A |

In this build the L298N also acts as the power distribution point — it takes 12 V directly from the battery and steps it down to supply **5 V DC** to the Arduino board and the ultrasonic sensors.

---

### 3.1.3 DC Motor

<div align="center">
<img src="figures/fig-3.3-dc-motor.jpg" alt="DC Motor" width="300">

*Fig. 3.3 — DC motor*
</div>

The movement and pace of the robot are managed by **4 DC motors at 400 RPM**, with a voltage range between **6–12 V**.

---

### 3.1.4 Ultrasonic Sensor

<div align="center">
<img src="figures/fig-3.4-ultrasonic-sensor.jpg" alt="HC-SR04 Ultrasonic Sensor" width="300">

*Fig. 3.4 — Ultrasonic sensor*
</div>

Robot obstacle detection is done using the **HC-SR04 Ultrasonic Sensor**.

| Parameter | Value |
|---|---|
| Operating voltage | 5 V DC |
| Current draw | < 2 mA |
| Quantity | 3 |

**Placement:** three of them have been deployed at the **front-left end**, the **front-right end** and the **middle** of the robot, to avoid obstacles while following the path.

Distance is derived in firmware from the echo pulse width:

```cpp
duration1 = pulseIn(echoPin1, HIGH);
distance1 = duration1 * 0.034 / 2;   // µs → cm, halved for the round trip
```

---

### 3.1.5 GPS Sensor

<div align="center">
<img src="figures/fig-3.5-gps-sensor.jpg" alt="GY-GPS6MV2 GPS module" width="320">

*Fig. 3.5 — GPS sensor*
</div>

A **GPS (Global Positioning System) module** finds an object's or receiver's specific location, velocity and time using satellite signals. It is made up of an **antenna** and a **GPS receiver chip**.

The GPS receiver chip talks with a number of satellites in orbit and gathers signals containing time-stamped data. By examining the timing discrepancies in these signals, the module can determine the distance from each satellite and pinpoint the exact position on Earth.

The module used in this build is the **GY-GPS6MV2**, carrying a **u-blox NEO-6M** receiver with a ceramic patch antenna.

---

### 3.1.6 Force Sensor

<div align="center">
<img src="figures/fig-3.6-force-sensor.jpg" alt="Force sensor" width="300">

*Fig. 3.6 — Force sensor*
</div>

A force sensor is a **transducer** that produces an electrical signal by converting an input mechanical load, weight, tension, compression or pressure. Another name for a force sensor is a **force transducer**.

In this build the FSR forms a resistor divider with a **10 kΩ pull-down** into the ESP8266's A0 pin — visible both in [Circuit 2](figures/fig-5.2-circuit-2.png) and in the test sketch of [Fig 7.2](figures/fig-7.2-force-sensor-output.png).

---

### 3.1.7 RFID Reader

<div align="center">
<img src="figures/fig-3.7-rfid-reader.jpg" alt="MFRC522 RFID Reader" width="300">

*Fig. 3.7 — RFID reader*
</div>

The **Mifare RC522 Module RFID Reader** reads the RFID tags and feeds the information back to the robot.

| Parameter | Value |
|---|---|
| Frequency | 13.56 MHz |
| Interface | SPI |

---

### 3.1.8 ESP8266

<div align="center">
<img src="figures/fig-3.8-esp8266.jpg" alt="ESP8266" width="300">

*Fig. 3.8 — ESP8266*
</div>

A microcontroller module with **Wi-Fi functionality**. It can connect to Wi-Fi networks and is intended for wireless communication. Using the ESP8266 we can also **create or host a web server** and use it to transmit data from sensors.

---

### 3.1.9 Buzzer

<div align="center">
<img src="figures/fig-3.9-buzzer.jpg" alt="Buzzer" width="260">

*Fig. 3.9 — Buzzer*
</div>

An audio signal device — a buzzer or beeper — can be **mechanical, electromechanical or piezoelectric** (piezo for short). Alarm clocks, timers, train systems and confirmation of user input such as a mouse click or keystroke are some common uses.

Here it is driven from **D0 (GPIO16)** of the ESP8266 and pulsed when theft is detected.

---

## 3.2 Software Used

### 3.2.1 Circuits.io

<div align="center">
<img src="figures/fig-3.10-circuits-io.jpg" alt="Circuits.io" width="440">

*Fig. 3.10 — Circuits.io*
</div>

Circuito.io is an online tool for designing complete electronic circuits. Users may **create, model and exchange** electronic circuits, choosing and connecting components — resistors, capacitors, integrated circuits and microcontrollers — on a virtual breadboard through a user-friendly interface.

Users can test and validate their designs by **simulating circuit behaviour in real time**, helping them comprehend how components interact and how signals move through the circuit. To assess the effectiveness of their designs, users can also examine **waveforms, voltage levels** and other factors.

> This was the tool ultimately chosen for both circuits in this project. See [§5.2](05-circuit-design.md#52-circuit-design) for why.

---

### 3.2.2 Arduino IDE

<div align="center">
<img src="figures/fig-3.11-arduino-ide.png" alt="Arduino IDE" width="440">

*Fig. 3.11 — Arduino IDE*
</div>

The **Arduino IDE** (Integrated Development Environment) is the software programme used for programming and uploading code to Arduino boards. It offers a user-friendly interface that simplifies writing, creating and uploading code for Arduino projects.

Notable features:

- Coding editor
- Code repository
- Compiler and uploader
- The serial monitor
- Board manager

---

### 3.2.3 Tinkercad

<div align="center">
<img src="figures/fig-3.12-tinkercad.jpg" alt="Tinkercad" width="440">

*Fig. 3.12 — Tinkercad*
</div>

A **free online electrical simulation and 3D modelling software**, easily accessible through a web browser. Tinkercad employs a condensed form of **constructive solid geometry** for model construction.

> Attempted for this project's circuits but abandoned — see [§5.2](05-circuit-design.md#52-circuit-design).

---

**Previous:** [← 2. Literature Survey](02-literature-survey.md) · **Next:** [4. Stages of Project Development →](04-development-stages.md)
