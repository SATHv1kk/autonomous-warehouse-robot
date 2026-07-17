# ⚠️ Errata — Known Bugs & Report Inconsistencies

The firmware in this repository is reproduced **exactly as submitted** in the MHB4448 final report (May 2023). Nothing has been silently corrected. This document is the honest record of every defect and internal inconsistency found when the submitted code was read back against the report body, the flowchart, and the result screenshots.

Preserving the defects and documenting them is deliberate: this repository is a faithful record of the submitted work, and the errata is more useful than a quietly-patched sketch that no longer matches the report it belongs to.

**Legend** — 🔴 Critical · 🟠 Major · 🟡 Minor · 🔵 Cosmetic

---

## 🔴 E-01 — The theft alarm always fires

**Where:** `firmware/esp8266_telemetry/esp8266_telemetry.ino`

```cpp
forceValue = analogRead(forceSensorPin);   // 0 … 1024
forceValue = forceValue/102.4;             // now 0 … 10  (kg)
if (forceValue <= 800) {                   // ← always true
  alert=1;
  digitalWrite(buzPin, HIGH);
  ...
}
```

`forceValue` is an `int`. After the division by 102.4 its range is **0–10**, so the test `<= 800` can never be false. The buzzer pulses and `alert` latches to 1 on **every single loop iteration**, regardless of whether the package is present.

**Evidence in the report itself.** Both dashboard screenshots show `Status : Stolen` and `Package Weight : 0`:

- [Fig 7.1 — Website](figures/fig-7.1-website.jpg) → `Status : Stolen`
- [Fig 5.5.4 — Example of website](figures/fig-5.5.4-example-of-website.jpg) → `Status : Stolen`

Fig 5.5.4 is captioned in the report as *"Example of website working normally without alert"* — but the screenshot underneath it reads **Stolen**. No screenshot anywhere in the report shows `Package is Safe`. The bug is visible in the report's own evidence.

**Root cause.** The report body (§5.5.2) states the intended rule:

> "the force sensor data it is divided by 102.4 so that the weight is transferred into kgs **if the force sensor value is less than 8 kgs** the buzzer is alarmed"

So the threshold should have been **8** (post-scaling, in kg). The flowchart instead says *"When force value drops below 800"* — i.e. the **pre-scaling** ADC threshold. The two thresholds belong to two different units, and the code applies the pre-scaling threshold to the post-scaling value.

**Suggested fix** — pick one unit and stay in it:

```cpp
int raw = analogRead(forceSensorPin);   // 0 … 1024
forceValue = raw / 102.4;               // 0 … 10 kg
if (forceValue < 8) {                   // kg, matches §5.5.2
```

or equivalently test `raw < 800` before scaling. Note `forceValue` should be `float` if you want sub-kilogram resolution — as an `int`, `102.3 / 102.4` truncates to `0`.

---

## 🔴 E-02 — `alert` never resets

**Where:** `firmware/esp8266_telemetry/esp8266_telemetry.ino`

`alert` is set to `1` when the threshold trips and is **never returned to `0`**. Even with E-01 fixed, the first genuine theft event would latch the dashboard to `Stolen` permanently — replacing the package would not clear it. Only a reboot resets the flag.

**Suggested fix:**

```cpp
if (forceValue < 8) {
  alert = 1;
  digitalWrite(buzPin, HIGH);
  delay(500);
  digitalWrite(buzPin, LOW);
} else {
  alert = 0;          // ← package restored
}
```

---

## 🟠 E-03 — Obstacle handling does not actually wait

**Where:** `firmware/arduino_mega_navigation/arduino_mega_navigation.ino`

```cpp
void pause(){
  int dist1 = urs1();
  int dist2 = urs2();
  int dist3 = urs3();
  if (dist1<20 || dist2<20 || dist3<20){
    stop();
  }
}
```

`pause()` samples the sensors **once** and calls `stop()` **once** if anything is within 20 cm. It does not loop. Control returns immediately to the caller, which continues its fixed `pause();delay(500);` chain and then re-asserts the direction on the next motion call.

The report describes different behaviour (§5.3, §5.5.1):

> "If any obstacle is detected by ultrasonic sensor the robot **stops and wait for the obstacle to pass away**"
> "On its way if it detects any obstacle it **waits until the obstacle is passed away**"

And the flowchart has an explicit *"Waiting till obstacle is removed"* state. The implemented behaviour is a **momentary stop that self-clears after 500 ms**, not a wait. In practice the robot stutters past an obstacle rather than holding for it.

**Suggested fix** — make it an actual blocking wait:

```cpp
void pause(){
  while (urs1() < 20 || urs2() < 20 || urs3() < 20) {
    stop();
    delay(50);
  }
}
```

Because the caller re-asserts direction after each `pause()`, this restores the documented stop-and-resume behaviour without restructuring the route sequences.

---

## 🟠 E-04 — A blocked path denies an otherwise valid tag

**Where:** `firmware/arduino_mega_navigation/arduino_mega_navigation.ino`

```cpp
if (content.substring(1) == "63 64 5F A0" && dist1 > 20 && dist2>20 && dist3>20)
{ ... }
else if (content.substring(1) == "90 52 CB 50" && dist1>20 && dist2>20 && dist3>20)
{ ... }
else
{
  Serial.println(" Access denied");
  delay(3000);
}
```

The obstacle check is fused into the **tag authorisation** condition. Presenting a valid, known tag while anything sits within 20 cm of any sensor falls through to the `else` branch and prints ` Access denied` — conflating "I don't recognise this tag" with "the path is blocked right now".

Since `dist1/2/3` are sampled at the very top of `loop()` — before the RFID early-returns — they are also **stale** by the time the comparison runs.

**Suggested fix** — separate authorisation from path-clearance:

```cpp
bool clear = (urs1() > 20 && urs2() > 20 && urs3() > 20);
if (content.substring(1) == "63 64 5F A0") {
  if (!clear) { Serial.println("Path blocked - waiting"); pause(); }
  routeRight();
} else if (content.substring(1) == "90 52 CB 50") {
  ...
} else {
  Serial.println(" Access denied");
}
```

---

## 🟡 E-05 — Dashboard refresh interval mismatch (5 s vs 10 s)

**Where:** `firmware/esp8266_telemetry/esp8266_telemetry.ino`

```cpp
setInterval(autorefresh, 10000);   // 10 seconds
```

Both the report body (§5.5.2) and the flowchart state **5 seconds**:

> "that data is refreshed for every 5 seconds so that it will be monitored continuously"
> *"Website is refreshed for every 5 seconds so that the data is monitored"* — flowchart

The firmware uses **10 000 ms**. Use `setInterval(autorefresh, 5000);` to match the documented behaviour.

---

## 🟡 E-06 — Flowchart transposition: "Arrive" precedes "Determine"

**Where:** Report §6.2, flowchart (p. 29)

The left-hand (navigation) column reads, in the original's own vertical order:

```
start → Initialise components → Scan RFID tag
      → Arrive at target location      ← ✗
      → Determine target location      ← ✗
      → Move towards target location → Obstacle detection → ...
```

A robot cannot arrive at a target before determining it, and the firmware does the opposite — the tag UID comparison (*determine*) precedes any motion (*arrive*). These two boxes are almost certainly transposed in the original figure; the intended order is *Determine* → *Move* → *Arrive*.

The README reproduces the original ordering faithfully and flags it. It is noted here rather than silently corrected.

---

## 🟡 E-07 — Date/time is computed but never displayed

**Where:** `firmware/esp8266_telemetry/esp8266_telemetry.ino`

`date_str` and `time_str` are built in full — including the +5:30 IST offset, hour wrap-around, 12-hour conversion and AM/PM suffix — and then **never used**. The served page renders only Status, Package Weight, Latitude, Longitude and the map. Roughly 40 lines of the loop are dead code.

Either surface them on the dashboard:

```cpp
s += "<tr><th style='text-align: left;'>Last Fix :</th><th style='text-align: left;'>"
     + date_str + " " + time_str + "</th></tr>";
```

...or remove the block.

---

## 🟡 E-08 — Zero-padding on a four-digit year

**Where:** `firmware/esp8266_telemetry/esp8266_telemetry.ino`

```cpp
if (year < 10)
  date_str += '0';
date_str += String(year);
```

`gps.date.year()` returns a four-digit year (e.g. `2023`), so `year < 10` is never true. Harmless, but the guard is meaningless — it was presumably copy-pasted from the day/month blocks above it.

---

## 🟡 E-09 — Abstract describes a design that was not built

**Where:** Report abstract (p. iv)

> "It uses an **ultrasonic sensor to detect if anything has been placed inside the bin** and only once when something is placed inside, the robot starts moving from a position to another."

The delivered system does not work this way. Payload presence is sensed by the **force sensor**, not an ultrasonic sensor; the ultrasonic sensors are used solely for obstacle avoidance. Motion is triggered by an **RFID tag scan**, not by payload placement.

The abstract also states:

> "Our strategy has been used and evaluated **in simulation**."

The project was in fact built and tested as physical hardware (Figs 4.1, 4.2, 6, 7.5). The abstract appears to describe an earlier concept that the final build moved past.

---

## 🔵 E-10 — Dead variables and functions

**Where:** `firmware/arduino_mega_navigation/arduino_mega_navigation.ino`

| Symbol | Issue |
|---|---|
| `int a=0;` | Declared, never read or written again. |
| `byte letter;` | Declared inside `loop()`, never used. |
| `void val()` | Defined, calls the three sensors, discards results. Never called (only referenced in commented-out lines). |
| `int dist1; int dist2; int dist3;` (globals) | Shadowed by identically-named locals in `loop()`, `val()` and `pause()`. The globals are never meaningfully read. |

None affect behaviour; all are noise.

---

## 🔵 E-11 — "Analog pins" used to describe digital pins

**Where:** Report §5.5.1

> "the int1 is connected to **7 analog pin** in Arduino mega and int2 is connected to 6 and with respectively int3 and int4 is connected to pin 5 and 4 **analog pins** of Arduino board"

Pins 4–7 on the Arduino Mega are **digital** pins, and `pinMode(in1, OUTPUT)` / `digitalWrite` treat them as such. The wiring is correct; only the wording is wrong. (The ultrasonic sensors genuinely do use analog pins A0–A5 — as digital I/O, which is valid on the Mega.)

---

## 🔵 E-12 — Wi-Fi credentials committed in source

**Where:** `firmware/esp8266_telemetry/esp8266_telemetry.ino`

```cpp
const char* ssid = "BATMAN";
const char* password = "";
```

Reproduced verbatim from the report annexure. The password is empty, so nothing sensitive is disclosed, but hard-coded credentials should be moved to a `secrets.h` excluded via `.gitignore` before this is used on any real network:

```cpp
// secrets.h  (git-ignored)
#define WIFI_SSID     "your-ssid"
#define WIFI_PASSWORD "your-password"
```

`.gitignore` in this repository already excludes `secrets.h` for this purpose.

---

## Summary

| ID | Severity | Issue |
|---|---|---|
| [E-01](#-e-01--the-theft-alarm-always-fires) | 🔴 | Theft alarm always fires (`<= 800` on a 0–10 value) |
| [E-02](#-e-02--alert-never-resets) | 🔴 | `alert` never resets to 0 |
| [E-03](#-e-03--obstacle-handling-does-not-actually-wait) | 🟠 | `pause()` doesn't wait, only stops momentarily |
| [E-04](#-e-04--a-blocked-path-denies-an-otherwise-valid-tag) | 🟠 | Obstacle in view → valid tag rejected as `Access denied` |
| [E-05](#-e-05--dashboard-refresh-interval-mismatch-5-s-vs-10-s) | 🟡 | Refresh 10 s in code vs 5 s documented |
| [E-06](#-e-06--flowchart-transposition-arrive-precedes-determine) | 🟡 | Flowchart: "Arrive" transposed before "Determine" |
| [E-07](#-e-07--datetime-is-computed-but-never-displayed) | 🟡 | Date/time computed, never displayed |
| [E-08](#-e-08--zero-padding-on-a-four-digit-year) | 🟡 | Zero-pad guard on a 4-digit year |
| [E-09](#-e-09--abstract-describes-a-design-that-was-not-built) | 🟡 | Abstract describes ultrasonic bin sensing + simulation |
| [E-10](#-e-10--dead-variables-and-functions) | 🔵 | Dead variables and unused `val()` |
| [E-11](#-e-11--analog-pins-used-to-describe-digital-pins) | 🔵 | "Analog pins" wording for digital pins 4–7 |
| [E-12](#-e-12--wi-fi-credentials-committed-in-source) | 🔵 | Hard-coded Wi-Fi credentials |
