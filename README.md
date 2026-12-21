# QMK Userspace — Picardas

Personal [QMK external userspace](https://docs.qmk.fm/newbs_external_userspace) for my custom keyboard keymaps. Firmware is built automatically on push via GitHub Actions and published to the **Releases** tab.

## Keyboards

### GMMK Pro Rev1 ISO (`gmmk/pro/rev1/iso:picardas`)

- Hold rotary knob for `_FN` (tap mutes, twist adjusts volume).
- Double-tap Left or Right Shift for Caps Word (off by default; toggle with `FN + Caps`).
- Flash `.bin` via QMK Toolbox (`FN + Esc` for bootloader; `FN + Del` to clear EEPROM).

![GMMK Pro Rev1 ISO Keymap](docs/gmmk-pro.svg)

### Lily58 Rev1 (`lily58/rev1:picardas`)

- Elite-Pi (RP2040), UK layout.
- Double-tap Left or Right Shift for Caps Word.
- Flash `.uf2` by double-tapping reset and dragging onto the `RPI-RP2` drive.

![Lily58 Base Layers](docs/lily58-base.svg)

![Lily58 Function Layers](docs/lily58-layers.svg)

## Building & Setup

- [QMK External Userspace Docs](https://docs.qmk.fm/newbs_external_userspace) — setup, adding targets (`qmk.json`), and local builds (`qmk userspace-compile`).
- [Upstream `qmk/qmk_userspace` README](https://github.com/qmk/qmk_userspace#readme) — original template instructions (GitHub Actions, local builds, and submodules).
- [QMK Newbs Guide](https://docs.qmk.fm/newbs) — installing QMK CLI and flashing firmware.
