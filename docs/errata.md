# ⚠️ Errata — Known Bugs & Report Inconsistencies

The firmware in this repository is exactly what I submitted in the MHB4448 final report (May
2023) — nothing has been quietly patched. This is my own list of the defects and inconsistencies
I found going back and comparing the submitted code against the report body, the flowchart, and
the result screenshots.

I'm leaving the defects in on purpose. A repo that's a faithful record of what I actually
submitted, with the problems written down, is more useful to me than a sketch I've quietly
touched up that no longer matches the report it's supposed to go with.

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

`forceValue` is an `int`. After dividing by 102.4 it's always somewhere in 0–10, so the test
`<= 800` can never actually be false. The buzzer pulses and `alert` latches to 1 on every single
loop iteration, whether or not the package is actually there.

**I found this by looking at my own report's screenshots.** Both dashboard screenshots show
`Status : Stolen` and `Package Weight : 0`:

- [Fig 7.1 — Website](figures/fig-7.1-website.jpg) → `Status : Stolen`
- [Fig 5.5.4 — Example of website](figures/fig-5.5.4-example-of-website.jpg) → `Status : Stolen`

Fig 5.5.4 is captioned "Example of website working normally without alert" — but the screenshot
right underneath it reads Stolen. There's no screenshot anywhere in the report showing
`Package is Safe`. The bug was sitting right there in my own evidence the whole time.

**Root cause.** The report body (§5.5.2) states what I intended:

> "the force sensor data it is divided by 102.4 so that the weight is transferred into kgs **if the force sensor value is less than 8 kgs** the buzzer is alarmed"

So the threshold should've been 8, in kg, after scaling. But the flowchart says "When force
value drops below 800" — the pre-scaling ADC threshold. I mixed the two units up, and the code
ended up applying the pre-scaling threshold to the post-scaling value.

**Fix** — pick one unit and stick to it:

```cpp
int raw = analogRead(forceSensorPin);   // 0 … 1024
forceValue = raw / 102.4;               // 0 … 10 kg
if (forceValue < 8) {                   // kg, matches §5.5.2
```

or equivalently test `raw < 800` before scaling. `forceValue` should probably be a `float` too
if I want sub-kilogram resolution — as an `int`, something like `102.3 / 102.4` just truncates
to `0`.

---

## 🔴 E-02 — `alert` never resets

**Where:** `firmware/esp8266_telemetry/esp8266_telemetry.ino`

`alert` gets set to `1` when the threshold trips and is never set back to `0`. Even with E-01
fixed, the first real theft event would latch the dashboard to `Stolen` for good — putting the
package back wouldn't clear it. Only a reboot resets the flag.

**Fix:**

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

`pause()` samples the sensors once and calls `stop()` once if anything's within 20 cm — it
doesn't loop. Control comes straight back to the caller, which carries on through its fixed
`pause();delay(500);` chain and re-asserts the direction on the next motion call regardless.

That's not what I described in the report (§5.3, §5.5.1):

> "If any obstacle is detected by ultrasonic sensor the robot **stops and wait for the obstacle to pass away**"
> "On its way if it detects any obstacle it **waits until the obstacle is passed away**"

And the flowchart has an explicit "Waiting till obstacle is removed" state. What I actually
built is a momentary stop that clears itself after 500 ms, not a wait — in practice the robot
just stutters past an obstacle instead of holding for it.

**Fix** — make it an actual blocking wait:

```cpp
void pause(){
  while (urs1() < 20 || urs2() < 20 || urs3() < 20) {
    stop();
    delay(50);
  }
}
```

Since the caller re-asserts direction after every `pause()` call, this gets back to the
documented stop-and-resume behavior without needing to touch the route sequences themselves.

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

I ended up fusing the obstacle check into the tag-authorization condition. So presenting a
perfectly valid, known tag while anything's within 20 cm of any sensor falls straight through
to the `else` branch and prints `Access denied` — which conflates "I don't recognize this tag"
with "the path happens to be blocked right now."

`dist1/2/3` are also sampled right at the top of `loop()`, before the RFID early-returns, so
they're stale by the time this comparison actually runs.

**Fix** — separate authorization from path-clearance:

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

Both the report body (§5.5.2) and the flowchart say 5 seconds:

> "that data is refreshed for every 5 seconds so that it will be monitored continuously"
> *"Website is refreshed for every 5 seconds so that the data is monitored"* — flowchart

The firmware actually uses 10,000 ms. `setInterval(autorefresh, 5000);` matches what I wrote up.

---

## 🟡 E-06 — Flowchart transposition: "Arrive" precedes "Determine"

**Where:** Report §6.2, flowchart (p. 29)

The left-hand navigation column reads, in the original figure's own order:

```
start → Initialise components → Scan RFID tag
      → Arrive at target location      ← ✗
      → Determine target location      ← ✗
      → Move towards target location → Obstacle detection → ...
```

A robot obviously can't arrive at a target before it's determined what that target is, and the
firmware does it the other way around — the tag UID comparison ("determine") happens before any
motion ("arrive"). I'm fairly sure these two boxes just got swapped when I put the figure
together; the intended order is Determine → Move → Arrive.

The README reproduces the original ordering faithfully and flags it rather than silently
fixing it.

---

## 🟡 E-07 — Date/time is computed but never displayed

**Where:** `firmware/esp8266_telemetry/esp8266_telemetry.ino`

`date_str` and `time_str` get built out in full — IST offset, hour wrap-around, 12-hour
conversion, AM/PM suffix, all of it — and then never actually used anywhere. The page only ever
renders Status, Package Weight, Latitude, Longitude, and the map. Something like 40 lines of the
loop are dead code.

Either surface it on the dashboard:

```cpp
s += "<tr><th style='text-align: left;'>Last Fix :</th><th style='text-align: left;'>"
     + date_str + " " + time_str + "</th></tr>";
```

...or just cut the block.

---

## 🟡 E-08 — Zero-padding on a four-digit year

**Where:** `firmware/esp8266_telemetry/esp8266_telemetry.ino`

```cpp
if (year < 10)
  date_str += '0';
date_str += String(year);
```

`gps.date.year()` returns a four-digit year (2023, say), so `year < 10` is never going to be
true. Harmless, but the guard doesn't do anything — I probably just copy-pasted it down from the
day/month blocks above without thinking about it.

---

## 🟡 E-09 — Abstract describes a design that was not built

**Where:** Report abstract (p. iv)

> "It uses an **ultrasonic sensor to detect if anything has been placed inside the bin** and only once when something is placed inside, the robot starts moving from a position to another."

That's not how the system I actually delivered works. Payload presence is sensed by the force
sensor, not an ultrasonic one — the ultrasonic sensors are only ever used for obstacle
avoidance. And motion is triggered by scanning an RFID tag, not by placing a payload.

The abstract also says:

> "Our strategy has been used and evaluated **in simulation**."

which isn't true either — I built and tested this as physical hardware (Figs 4.1, 4.2, 6, 7.5).
I think the abstract is just describing an earlier concept I moved past by the time I finished
the actual build, and I never went back and updated it.

---

## 🔵 E-10 — Dead variables and functions

**Where:** `firmware/arduino_mega_navigation/arduino_mega_navigation.ino`

| Symbol | Issue |
|---|---|
| `int a=0;` | Declared, never read or written again. |
| `byte letter;` | Declared inside `loop()`, never used. |
| `void val()` | Defined, calls the three sensors, discards the results. Never called (only shows up in commented-out lines). |
| `int dist1; int dist2; int dist3;` (globals) | Shadowed by identically-named locals in `loop()`, `val()`, and `pause()`. The globals never get meaningfully read. |

None of this affects behavior — just leftover noise from development.

---

## 🔵 E-11 — "Analog pins" used to describe digital pins

**Where:** Report §5.5.1

> "the int1 is connected to **7 analog pin** in Arduino mega and int2 is connected to 6 and with respectively int3 and int4 is connected to pin 5 and 4 **analog pins** of Arduino board"

Pins 4–7 on the Arduino Mega are digital pins, and `pinMode(in1, OUTPUT)` / `digitalWrite`
treat them that way in the code — the wiring itself is fine, I just used the wrong word writing
it up. (The ultrasonic sensors do genuinely use the analog-labeled pins A0–A5, but as digital
I/O, which is a perfectly normal thing to do on the Mega.)

---

## 🔵 E-12 — Wi-Fi credentials committed in source

**Where:** `firmware/esp8266_telemetry/esp8266_telemetry.ino`

```cpp
const char* ssid = "BATMAN";
const char* password = "";
```

Reproduced verbatim from the report annexure. The password's empty, so there's nothing
sensitive actually exposed here, but hard-coded credentials should really live in a `secrets.h`
excluded via `.gitignore` before anyone uses this on a real network:

```cpp
// secrets.h  (git-ignored)
#define WIFI_SSID     "your-ssid"
#define WIFI_PASSWORD "your-password"
```

`.gitignore` in this repository already excludes `secrets.h` for exactly this reason.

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
