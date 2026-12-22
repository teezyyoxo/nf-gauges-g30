<!-- SPDX-License-Identifier: MPL-2.0 -->
<p align="center">
  <img src="docs/hero.jpg" alt="Gauges · G30 edition for NBT Evo" width="1200" />
</p>

<p align="center">
  <a href="CHANGELOG.md"><img src="docs/status.svg" alt="Preview 0.1.2 · NBT Evo · Bridge 1.10 · MPL-2.0" width="491" /></a>
</p>

<p align="center">
  <strong>See what the car can tell you right now.</strong><br />
  Browse live instruments, review peaks and see which data sources are responding.
</p>

<p align="center">
  <a href="#choose-a-source">Choose a source</a> &nbsp;·&nbsp;
  <a href="#screenshots">Screenshots</a> &nbsp;·&nbsp;
  <a href="#build">Build</a> &nbsp;·&nbsp;
  <a href="#roadmap">Roadmap</a> &nbsp;·&nbsp;
  <a href="CHANGELOG.md">Changelog</a>
</p>

> [!IMPORTANT]
> **Developer preview.** This fork uses [`tg-gauges`](release/package.args) and appears as **Gauges Dev**. No signed build has been published. Modifying the head unit can disable it and require professional recovery. Read the [disclaimer](DISCLAIMER.md) before testing. Use the controls only while parked.

## Choose a source

| Setting | Where readings come from |
| --- | --- |
| **Automatic** | Engine diagnostics first, with iDrive car data filling supported gaps |
| **DME** | Diagnostic readings from the vehicle |
| **Car data** | The head unit’s own signals, including speed and RPM where available |
| **Demo** | Simulated readings for a desktop or parked preview |

Turn or tilt the controller to change pages. Push to reset peaks and curves. Press **BACK** to exit. In settings, choose metric or imperial, set the boost scale and select lambda or air-fuel ratio.

## Screenshots

These 0.1.2 screenshots use **Demo** as the data source. The Connection page shows the selected source, request counts and iDrive data status. Its control hints are centered along the bottom.

**Connection**

![Demo connection page with centered page, reset and close controls](docs/screens/connection-g30.png)

**Engine**

![Demo boost, lambda and timing instruments](docs/screens/engine-g30.png)

## Transmission

On supported 8-speed automatics, **Gearbox oil** uses the built-in read `18 DA12` from [Gauges 0.19.0](https://github.com/NBTFoundry/nf-gauges/tree/752836026436abde7073ce45859ffd5ed4299f11). A missing or invalid reply leaves the value blank. Look for `dme: 18 da12` in the log.

## When identification times out

The **Connection** page can show both **DME did not answer** and **iDrive car data receiving**. Those readings travel through different paths. Select Car data to review just the signals that iDrive supplies.

When engine identification times out or has no route over Manager’s MOST link, Gauges tries one independent built-in read at most every six seconds. It rotates through wheel speeds, the gear selector, the shift program and gearbox oil temperature. Each requires a valid reply. A wheel-speed reply cannot supply missing boost.

Custom [definition files](https://github.com/NBTFoundry/nf-gauges/blob/752836026436abde7073ce45859ffd5ed4299f11/README.md#definition-files) continue to take precedence over the corresponding built-in groups.

## Build

Use the [pinned SDK](https://github.com/NBTFoundry/sdk/tree/f741f167e8e1702ae44a6362c2d3ca4f724759ef) in `../sdk` with its submodules. The full Linux build needs Python 3, GCC and the X11, EGL and GLES development headers. The first command runs the focused regression tests without a car.

```sh
bash tests/preview.sh
make host test
```

For the head unit, run `make -C ../sdk toolchain` once, then `make qnx qnx-check`. Signing is a separate step. See the [original build and usage notes](https://github.com/NBTFoundry/nf-gauges/blob/752836026436abde7073ce45859ffd5ed4299f11/README.md) for additional dependencies and background.

## Roadmap

- [x] Exercise partial connectivity with a simulated MOST connection.
- [ ] Check actual wheel and gearbox availability on a parked G30.
- [ ] Make the source and age of each reading visible on the Connection page.

## Credits

This independent [NBT Manager](https://github.com/NBTFoundry/manager) fork starts from [NBTFoundry/nf-gauges](https://github.com/NBTFoundry/nf-gauges/tree/e99b5a01fb2ed5f9595c610af951bc3c8e4b1fb7) · [MPL-2.0](LICENSE). Original Gauges project by NBTFoundry. The bundled fonts use OFL-1.1. See [third-party notices](legal/NOTICE.txt).

---

<p align="center">
  <strong>G30 &nbsp; / &nbsp; NBT Evo</strong><br />
  <a href="https://github.com/teezyyoxo/mdeck-engine-codes-g30">MDeck Engine Codes</a> &nbsp;·&nbsp; <a href="https://github.com/teezyyoxo/mdeck-gauges-g30">MDeck Gauges</a> &nbsp;·&nbsp; <a href="https://github.com/teezyyoxo/mdeck-shift-g30">MDeck Shift</a> &nbsp;·&nbsp; <a href="https://github.com/teezyyoxo/nbt-manager-decks-g30">NBT Manager Decks</a><br />
  <a href="https://github.com/teezyyoxo/bmw-evo-compass-g30">Compass</a> &nbsp;·&nbsp; <strong>Gauges</strong> &nbsp;·&nbsp; <a href="https://github.com/teezyyoxo/nf-diagnostics-g30">Diagnostics</a> &nbsp;·&nbsp; <a href="https://github.com/teezyyoxo/nf-aura-g30">Aura</a>
</p>
