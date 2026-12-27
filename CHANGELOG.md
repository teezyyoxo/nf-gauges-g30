<!-- SPDX-License-Identifier: MPL-2.0 -->
# Gauges · Changelog

This fork tracks its own [VERSION](VERSION). The development packages use [`tg-gauges`](release/package.args) to keep catalog installations separate.

## 0.2.0 · December 27, 2026

Based on [Gauges 0.25.0](https://github.com/NBTFoundry/nf-gauges/tree/a85efaa2f28bcac911f5dc56456fb3bef8ee4e35) · Dev sequence **2000** · NBT Evo ARMv7

- Remember the last page and graph mode. Plot sparse RPM readings, improve negative torque scaling and add diesel boost and filter readings.
- Offer live RPM and gear on the optional HUD channel. The setting defaults to off. The five diagnostic permissions remain read-only.
- Use the current request’s MOST route for the G30 fallback. Keep manual definitions ahead of built-ins and keep whole PID numbers in the connection summary.
- Run the G30 fallback tests as part of `make test` alongside the upstream suite.
- Switch to Manager’s module runner on bridge 1.26. Add Czech, Polish, Portuguese, Russian, Korean and Traditional Chinese. Leave keys 1–8 to iDrive with Manager 0.57.0 or later.

Use the existing Dev signing key. Update Manager to at least 0.54.0 first. Hardware validation is pending. The [original upstream 0.2.0 notes](release/notes/upstream/0.2.0.md) describe a separate release.

## 0.1.2 · December 22, 2026

- Centered the page, reset and close hints on the Connection screen.
- Retained the [engine instruments](docs/screens/engine-g30.png) and the existing G30 fallback reads.

![Demo connection page with centered page, reset and close controls](docs/screens/connection-g30.png)

[View all screenshots](README.md#screenshots) · Developer preview 0.1.2 · Sequence 1002

Desktop simulation. In-car testing is pending.

## 0.1.1 · December 22, 2026

Integrated [Gauges 0.19.0](https://github.com/NBTFoundry/nf-gauges/tree/752836026436abde7073ce45859ffd5ed4299f11), including 8-speed automatic gearbox oil temperature, updated translations and tests. The G30 fallback now includes gearbox oil in the same six-second rotation. A custom temperature definition keeps priority.

Developer package sequence 1001. In-car validation pending.

## 0.1.0 · December 21, 2026

Development started December 21, 2026. Hardware validation is pending.

### Independent readings

- On a MOST identification timeout or missing route, allow one eligible built-in DSC or EGS read per six-second interval.
- Group channels from the same response. Validate lengths and decoded values before publishing samples, and skip groups superseded by custom definitions.
- Distinguish a MOST route failure from a missing gateway in debug output.

### Tests

- Covered the six-second limit and rotation order. An offline bridge test returns wheel speeds after an identification timeout and checks that boost remains unavailable.

### Fork history

- Started the independent preview series with a new [README](README.md), original banner, build steps and roadmap. The package build defaults to the version in VERSION and sequence `1000` for this preview.
- Based on [NBTFoundry/nf-gauges · 0.18.1](https://github.com/NBTFoundry/nf-gauges/tree/e99b5a01fb2ed5f9595c610af951bc3c8e4b1fb7) at [`e99b5a01`](https://github.com/NBTFoundry/nf-gauges/commit/e99b5a01fb2ed5f9595c610af951bc3c8e4b1fb7). [Earlier history](https://github.com/NBTFoundry/nf-gauges/commits/e99b5a01fb2ed5f9595c610af951bc3c8e4b1fb7/) stays with the original project.
