# 4. Stages of Project Development

> Chapter 4 of the MHB4448 final report, *Design and Development of Warehouse Robot*.

The process of this project was taken into **four stages**: research, primary, intermediate and final integration.

```mermaid
flowchart LR
    R["🔍 4.1 Research<br/><small>Understand the domain<br/>and existing systems</small>"]
    P["🎯 4.2 Primary<br/><small>Select the sensors</small>"]
    I["🔧 4.3 Intermediate<br/><small>Design circuits,<br/>write firmware</small>"]
    G["🤖 4.4 Integration<br/><small>Build, then upgrade</small>"]
    R --> P --> I --> G

    style R fill:#3498db,stroke:#21618c,color:#fff
    style P fill:#9b59b6,stroke:#633974,color:#fff
    style I fill:#e67e22,stroke:#a04000,color:#fff
    style G fill:#27ae60,stroke:#1e8449,color:#fff
```

---

## 4.1 Research Stage

The basic stage is research. In this stage we gain knowledge of the project we are going to do, and with that we get to know about the **existing systems** already working in the real world.

Once we had well-gained knowledge of the existing system and the sensors we were going to use, we planned to move into the primary stage.

---

## 4.2 Primary Stage

In the primary stage we went through **types and selection of sensors** needed for this project.

After going through recent studies, we decided to use:

| Sensor | Purpose |
|---|---|
| **Ultrasonic sensor** | Obstacle detection |
| **RFID tag reader** | Assigning a path for the robot to move and reach its destination |

**Destinations are selected depending upon the tag placed on the RFID sensor.**

---

## 4.3 Intermediate Stage

In this stage, after selecting the sensors, we tried to make a circuit using open circuit-designing software such as **Tinkercad** and **Circuits.io**.

After designing the circuit, we tried coding the circuit in the **Arduino IDE** software to make the circuit work according to our need. When the coding part was completed, we started to integrate the hardware.

---

## 4.4 Integration Stage

We started to integrate the project with the hardware components we had:

- Arduino Mega
- Ultrasonic sensors — 3
- L298N motor driver
- 12 V DC motors
- RFID tag reader
- 12 V battery

<div align="center">
<img src="figures/fig-4.1-integration-of-the-hardware.jpg" alt="Integration of the hardware" width="460">

*Fig. 4.1 — Integration of the hardware*
</div>

### The upgrade

Later we decided to upgrade it to a better robot. We added:

| Addition | Why |
|---|---|
| **ESP8266 microcontroller** | Built-in Wi-Fi |
| **GPS module** | To know the locations of the robot |
| **Force sensor** | Theft alarm system |
| **Buzzer** | To make a beep noise when the package is stolen |

All warehouse data is monitored on a **website which runs through a webserver created using the ESP8266**.

Here is the warehouse robot after the upgrades:

<div align="center">
<img src="figures/fig-4.2-testing-of-the-robot.jpg" alt="Testing of the robot" width="460">

*Fig. 4.2 — Testing of the robot*
</div>

---

**Previous:** [← 3. Hardware & Software](03-hardware-and-software.md) · **Next:** [5. Hardware Development →](05-circuit-design.md)
