<!-- SPDX-License-Identifier: MPL-2.0 -->
# Gauges · Changelog

This fork tracks its own [VERSION](VERSION). The development packages use [`tg-gauges`](release/package.args) to keep catalog installations separate.

## 0.1.0 · Unreleased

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
