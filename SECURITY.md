# Security Policy

## Scope

This repository contains firmware for an academic prototype robot. It is **not production software** and carries no security guarantees. Please read this before deploying any part of it on a real network.

## Known security characteristics

These are inherent to the design as submitted. They are documented, not accepted as safe:

| | Characteristic |
|---|---|
| 🔓 | **The dashboard is unauthenticated.** Anyone on the same network can read the robot's position and payload state at its IP. There is no login, no token, no ACL. |
| 🔓 | **Traffic is plain HTTP.** No TLS. Coordinates and status are sent in the clear and are trivially interceptable on the LAN. |
| 🔑 | **Wi-Fi credentials are hard-coded** in `firmware/esp8266_telemetry/esp8266_telemetry.ino`, reproduced verbatim from the report annexure. See [E-12](docs/errata.md#-e-12--wi-fi-credentials-committed-in-source). |
| 🏷️ | **RFID UIDs are not a security control.** Mifare Classic UIDs are readable and cloneable with commodity hardware. The `Authorized access` / `Access denied` wording in the firmware describes routing, **not** authentication — treat it as such. |
| 📍 | **The dashboard discloses physical location.** Exposing it beyond a trusted LAN reveals where the robot — and its payload — physically is. |
| 🚨 | **The theft alarm is unreliable.** It currently fires unconditionally ([E-01](docs/errata.md#-e-01--the-theft-alarm-always-fires)) and never resets ([E-02](docs/errata.md#-e-02--alert-never-resets)). **Do not rely on it to protect anything of value.** |

## Before you deploy this anywhere real

1. **Move credentials out of source** into a git-ignored `secrets.h`
2. **Keep the robot off untrusted networks** — a dedicated, isolated VLAN or SSID
3. **Never port-forward or expose the dashboard to the internet**
4. **Add authentication** if the dashboard needs to be reachable beyond a trusted LAN
5. **Fix [E-01](docs/errata.md#-e-01--the-theft-alarm-always-fires) and [E-02](docs/errata.md#-e-02--alert-never-resets)** before treating the theft alarm as functional
6. **Don't use RFID UIDs for access control** — use a real authentication scheme if that's the goal

## Reporting a vulnerability

If you find a security issue in this code, please open an issue describing it. Given the archival, educational nature of this repository, there is no private disclosure process and no security support commitment.

If the issue is already covered in [`docs/errata.md`](docs/errata.md) or listed above, it's known — comment on the existing entry rather than filing a new report.

## Supported versions

| Version | Supported |
|---|---|
| 1.0.0 (as-submitted) | Archival only — no security updates |

This code is provided for **educational and reference purposes**, without warranty, under the [GNU GPL v3](LICENSE).
