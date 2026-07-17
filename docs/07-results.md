# 7. Results

> Chapter 7 of the MHB4448 final report, *Design and Development of Warehouse Robot*.

The prototype was completed and tested end-to-end. This chapter presents the captured evidence.

---

## 7.1 The website

<div align="center">
<img src="figures/fig-7.1-website.jpg" alt="Website" width="820">

*Fig. 7.1 — Here is how the website looks*
</div>

The dashboard served directly from the ESP8266, showing package status, live weight, GPS coordinates and an embedded Google Maps view of the robot's position.

**Captured values:**

| Field | Value |
|---|---|
| Server IP | `192.168.56.93` |
| Status | `Stolen` |
| Package Weight | `0` |
| Latitude | `12.804564` |
| Longitude | `80.223709` |
| Resolved location | 12°48'16.4"N 80°13'25.4"E — R63F+RF9, Padur, Tamil Nadu 603103 |
| Landmark | Hindustan Institute of Technology & Science |
| Date of capture | 15 May 2023, 08:47 PM IST |

The GPS fix resolves to the project's own campus, confirming end-to-end operation of the satellite → TinyGPS++ → webserver → map chain.

> ⚠️ `Status: Stolen` with `Package Weight: 0` here is the always-fire bug, not a genuine theft event. See [E-01](errata.md#-e-01--the-theft-alarm-always-fires).

---

## 7.2 Force sensor output

<div align="center">
<img src="figures/fig-7.2-force-sensor-output.png" alt="Force sensor output" width="820">

*Fig. 7.2 — Force sensor output*
</div>

The FSR characterisation run, captured in the Arduino IDE 2.0.4 Serial Monitor at 9600 baud on COM10. The test sketch reads the FSR through a 10 kΩ pull-down on A0:

```cpp
int fsrPin = 0;      // the FSR and 10K pulldown are connected to a0
int fsrReading;      // the analog reading from the FSR resistor divider

void setup(void) {
  Serial.begin(9600);
}

void loop(void) {
  fsrReading = analogRead(fsrPin);
  Serial.print("Analog reading = ");
  ...
```

**Observed range:**

| Reading | Classification |
|---|---|
| `0` | No pressure |
| `43` – `195` | Light touch |
| `201` – `252` | Light squeeze |

This characterisation is what establishes the 0–1024 ADC span that the telemetry firmware divides by 102.4 to reach kilograms.

---

## 7.3 IP created using ESP8266

<div align="center">
<img src="figures/fig-7.3-ip-created-using-esp8266.jpg" alt="IP created using ESP8266" width="700">

*Fig. 7.3 — IP created using ESP8266*
</div>

The ESP8266 associating with the network and starting its server, printing the assigned address to the Serial Monitor at 115200 baud — the address the dashboard is then reachable at.

---

## 7.4 Theft alarm

<div align="center">
<img src="figures/fig-7.4-theft-alarm.png" alt="Theft alarm" width="700">

*Fig. 7.4 — Theft alarm*
</div>

The browser `Package Stolen` pop-up, raised by the injected script when the `alert` flag is set:

```javascript
let status = 1;
let pakageStatus = document.getElementById('pakage');
if (status == '1') {
  pakageStatus.innerText = 'Stolen';
  alert('Package Stolen');
}
```

Concurrently the buzzer on D0 is pulsed for 500 ms.

---

## 7.5 Completed hardware model

<div align="center">
<img src="figures/fig-7.5-complete-hardware-model.jpg" alt="Complete hardware model" width="620">

*Fig. 7.5 — Completed hardware model*
</div>

The finished two-tier prototype: the ply base carries the four 400 RPM drive motors, the L298N and the Arduino Mega; the acrylic upper deck carries the RFID reader, the NodeMCU and the payload bay with its FSR. The three HC-SR04 sensors are mounted front-left, centre and front-right.

---

## Summary of outcomes

| # | Objective | Outcome | Evidence |
|---|---|---|---|
| 1 | Autonomous delivery at efficient cost | ✅ Achieved | Fig 7.5 |
| 2 | RFID tag reader sets delivery locations | ✅ Achieved — 2 tags, 2 destinations | Fig 5.3, §5.5.1 |
| 3 | Ultrasonic obstruction detection | ✅ Achieved — 20 cm stop threshold | Fig 4.2 |
| 4 | GPS tracks robot location in real time | ✅ Achieved — fix resolved to campus | Fig 7.1 |
| 5 | ESP8266 creates a server, website at an IP | ✅ Achieved — `192.168.56.93` | Fig 7.3 |
| 6 | Track weight and location simultaneously | ✅ Achieved | Fig 7.1 |
| 7 | Force sensor identifies when package is lost | ⚠️ Partially — alarm fires, but unconditionally | Fig 7.2, 7.4, [E-01](errata.md#-e-01--the-theft-alarm-always-fires) |
| 8 | Payload up to 10 kg | ✅ By design | §5.3 |

Seven of the eight objectives from [§1.3](01-introduction.md#13-objective) were met outright. The eighth — theft identification — works in the sense that detection, buzzer and web alert all fire and were demonstrated, but the threshold comparison makes the alarm unconditional rather than conditional on actual loss.

---

**Previous:** [← 6. Methodology](06-methodology.md) · **Next:** [8. Conclusion & Future Scope →](08-conclusion-and-future-scope.md)
