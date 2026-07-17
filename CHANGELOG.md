# Changelog

All notable changes to this project are documented here.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/), and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

Nothing yet.

---

## [1.0.0] — 2023-05-15

The project as submitted for MHB4448. This is the state captured in the final report and is preserved verbatim.

### Added

- **Navigation firmware** (`firmware/arduino_mega_navigation`) — Arduino Mega 2560
  - MFRC522 RFID tag reading over SPI, with two UIDs mapped to two destinations
  - Three HC-SR04 ultrasonic sensors with a 20 cm obstacle threshold
  - L298N differential drive: forward, backward, left turn, right turn, stop
  - Scripted out-and-back route sequences per tag
- **Telemetry firmware** (`firmware/esp8266_telemetry`) — ESP8266 NodeMCU
  - Wi-Fi station mode with serial-reported IP
  - u-blox NEO-6M GPS parsing via TinyGPS++, with IST time conversion
  - Force-sensor payload monitoring, ADC scaled to kilograms
  - Buzzer theft alarm on D0
  - Self-hosted web dashboard on port 80 with an embedded Google Maps view
- **Hardware**
  - Two-tier chassis carrying four 400 RPM DC motors, rated to a 10 kg payload
  - Two-circuit architecture sharing a single 12 V battery
  - Circuits designed and simulated in Circuits.io

### Verified

- Robot navigates to RFID-selected destinations and returns home
- Obstacles within 20 cm halt the drive
- GPS fix resolved to 12.804564, 80.223709 (Padur campus)
- Dashboard served at `192.168.56.93`
- FSR characterised across the 0–252 analog range

### Known issues

Twelve defects and report inconsistencies are catalogued in [`docs/errata.md`](docs/errata.md), including two critical ones: the theft alarm fires unconditionally ([E-01](docs/errata.md#-e-01--the-theft-alarm-always-fires)) and the `alert` flag never resets ([E-02](docs/errata.md#-e-02--alert-never-resets)).

These are **preserved, not fixed**, so that this repository remains a faithful record of the submitted work.

---

## Repository history

This section tracks changes to the *repository*, distinct from the project itself.

### Documentation release — 2026-07-17

- Full report reproduced as navigable documentation across 10 documents
- 28 figures extracted from the report at source resolution
- Errata compiled: 12 entries, each with evidence and a suggested fix
- Complete pin map cross-checked against the report body, Table 1, and both sketches — no pin-level discrepancies found
- Annotated bill of materials with power architecture
- Continuous integration compiling both sketches on every change
- Navigation sketch verified to compile and link cleanly (10,142 bytes flash, 399 bytes RAM)

[Unreleased]: https://github.com/SATHv1kk/autonomous-warehouse-robot/compare/v1.0.0...HEAD
[1.0.0]: https://github.com/SATHv1kk/autonomous-warehouse-robot/releases/tag/v1.0.0
