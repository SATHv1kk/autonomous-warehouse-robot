# 5. Hardware Development

> Chapter 5 of the MHB4448 final report, *Design and Development of Warehouse Robot*.

## 5.1 Study on Autonomous Warehouse Robots

Recent studies on autonomous warehouse robots looked at how effectively autonomous robots with cutting-edge sensing and navigation systems could do a variety of jobs, including **inventory control, order fulfilment and the movement of goods** inside huge warehouses.

The results demonstrated the substantial increases in **operational effectiveness, cost savings and higher productivity** that can be realised by employing warehouse robots. In order to maximise performance and guarantee a smooth workflow, the studies also highlighted the significance of **human-robot collaboration** and the necessity of successfully integrating these robots into the current warehouse infrastructure.

Overall, the studies showed how warehouse robots have the power to revolutionise operations and raise the level of efficiency in contemporary warehousing.

After going through a lot of research we decided to develop a **prototype of an autonomous warehouse robot built on low cost and high efficiency**.

---

## 5.2 Circuit Design

For circuit design we used **Circuits.io** to develop and test components in a virtual workspace so that we could proceed with further improvement.

We also tried other software — **Tinkercad** and **Proteus Design Suite** — but we failed to make a circuit due to **missing components and libraries** in those tools.

We finally settled on Circuits.io because:

- It contains more components to design and test circuits
- It provides **firmware** you can change and modify from the Arduino IDE

Two circuits were developed.

### 5.2.1 Arduino Mega Circuit

Components:

- Arduino Mega
- Ultrasonic sensors
- L298N motor driver
- 12 V DC motors
- RFID tag reader

<div align="center">
<img src="figures/fig-5.1-circuit-1.png" alt="Circuit-1" width="760">

*Fig. 5.1 — Circuit-1*
</div>

### 5.2.2 ESP8266 Circuit

Components:

- ESP8266 module
- GPS sensor
- Force sensor

<div align="center">
<img src="figures/fig-5.2-circuit-2.png" alt="Circuit-2" width="760">

*Fig. 5.2 — Circuit-2*
</div>

---

## 5.3 Sample Prototype

At first we decided to make a prototype of an automated delivery robot, so we started with:

- RFID tag reader
- **Arduino Uno**
- 12 V battery
- 12 V DC motor — capable of holding a payload up to **10 kg**
- Ultrasonic sensors for obstacle detection

**How it works:** the robot waits in its initial position. A tag with an ID is placed on the RFID sensor, and according to the tag we placed, the robot moves to reach the destination. We used **two types of tags with different IDs**, so that each tag has its own destination.

If any obstacle is detected by an ultrasonic sensor the robot **stops and waits for the obstacle to pass away** — by this the robot only stays in the given path and will not slip away from it.

<div align="center">
<img src="figures/fig-5.3-sample-prototype.jpg" alt="Sample prototype" width="440">

*Fig. 5.3 — Sample prototype*
</div>

> ⚠️ Heads up — my `pause()` doesn't actually wait for the obstacle to clear, it just stops for a moment and carries on. See [E-03 in the errata](errata.md#-e-03--obstacle-handling-does-not-actually-wait).

---

## 5.4 Developing Prototype

After creating the prototype, we decided to develop it by adding more features to our automated delivery bot, such as **GPS connectivity** and a **theft alarm**.

We added the **ESP8266 module** so that we would be able to track real-time data from the robot: its current location and the weight of the package placed on it.

---

## 5.5 Final Hardware Integration

We successfully added the GPS module and integrated it with the ESP8266 so that we can see **latitudes and longitudes** of the robot. After getting latitudes and longitudes in the serial monitor, we decided to run a **webserver on the ESP8266** so that the location data is transferred to a basic website.

We then added the **force sensor** into the circuit so that the weight is monitored, and this data is also transferred to the webserver for real-time update.

At this stage we have **two different circuits**: one using the Arduino Mega and the other using the ESP8266 module. Both modules operate at **5 V**, which comes from the motor driver — it steps down from the 12 V battery.

---

### 5.5.1 Arduino Mega Circuit

<div align="center">
<img src="figures/fig-5.5.1-arduino-circuit.jpg" alt="Arduino circuit" width="620">

*Fig. 5.5.1 — Arduino circuit*
</div>

#### Connection between Arduino and RFID sensor

*Table 1*

| RFID sensor | Arduino Mega |
|---|---|
| SDA | 10 |
| SCK | D52 |
| MOSI | D51 |
| MISO | D50 |
| IRQ | N/A |
| GND | GND |
| RST | D9 |

#### Other connections

The **trig and echo pins** of the three ultrasonic sensors are connected to the Arduino Mega at **A0, A1** and **A2, A3** and **A4, A5**, and they are connected to the 5 V DC supply.

For the **L298N motor driver**: IN1 is connected to pin **7**, IN2 to **6**, IN3 to **5** and IN4 to **4**. The L298N has a direct power supply of 12 V and it powers the Arduino board and ultrasonic sensors with 5 V DC.

> ⚠️ I called pins 4–7 "analog pins" above — they're actually digital pins, just a wording slip on my part. See [E-11 in the errata](errata.md#-e-11--analog-pins-used-to-describe-digital-pins).

#### Here is how the circuit works

When the Arduino is powered on it **waits for the tag reader to detect a tag**. When a tag is placed on the RFID tag reader it identifies the card and starts to reach the destination depending on the tag provided.

On its way, if it detects any obstacle it **waits until the obstacle is passed away**, so that it won't slip from the path. After reaching the destination the robot waits until the delay time ends and then starts to come back to its initial position — and the cycle repeats.

---

### 5.5.2 ESP8266 Circuit

<div align="center">
<img src="figures/fig-5.5.2-esp8266-circuit.png" alt="ESP8266 circuit" width="620">

*Fig. 5.5.2 — ESP8266 circuit*
</div>

The **GPS module** RX and TX pins are connected to **D1** and **D2** of the ESP8266. The **force sensor** is connected to **A0**. A **buzzer** — not present in the circuit diagram — was later added and connected to the **D0** pin.

#### Here is how the circuit works

1. When the ESP8266 is powered on it **creates an IP** using the `ESP8266WiFi.h` library, and it also powers the GPS module and force sensor via the **3 V output supply** from the module.
2. After creating the IP address, a **pre-made HTML page** is accessed through that IP.
3. When the GPS module connects to satellites it sends **longitude and latitude** data to the ESP8266, which updates the webserver. That data is refreshed **every 5 seconds** so it is monitored continuously.
4. The force sensor connected to A0 sends input data ranging from **0 to 1024**. On receiving it, the value is **divided by 102.4** so that the weight is converted into kilograms. If the force sensor value is **less than 8 kg**, the buzzer is alarmed and a pop-up is shown on the website.

> ⚠️ Two things above don't quite match what I actually shipped: the refresh is 10 s in code, not 5 s ([E-05](errata.md#-e-05--dashboard-refresh-interval-mismatch-5-s-vs-10-s)), and the threshold is coded as `<= 800` against a post-scaling 0–10 value rather than `< 8` kg — which means the alarm always fires ([E-01](errata.md#-e-01--the-theft-alarm-always-fires)).

#### Example of pop-up alert

<div align="center">
<img src="figures/fig-5.5.3-example-of-popup-alert.png" alt="Example of pop-up alert" width="620">

*Fig. 5.5.3 — Example of pop-up alert*
</div>

#### Example of website working normally without alert

<div align="center">
<img src="figures/fig-5.5.4-example-of-website.jpg" alt="Example of website" width="620">

*Fig. 5.5.4 — Example of website*
</div>

> ⚠️ I captioned this figure "working normally without alert" in the report, but the screenshot itself actually reads `Status : Stolen` — direct evidence of [E-01](errata.md#-e-01--the-theft-alarm-always-fires), which I only noticed looking back at this later.

This is how the ESP8266 works by enabling **location tracking and theft detection**.

---

### Final model

By these two circuits working simultaneously our hardware model is completed and ready to use. We made this model at **low cost** compared with other warehouse robots available in autonomous operations throughout the world.

<div align="center">
<img src="figures/fig-6-final-hardware-model.jpg" alt="Final hardware model" width="500">

*Fig. 6 — Final hardware model*
</div>

---

**Previous:** [← 4. Development Stages](04-development-stages.md) · **Next:** [6. Methodology →](06-methodology.md)
