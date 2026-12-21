# QMK Userspace — Picardas

Personal [QMK external userspace](https://docs.qmk.fm/newbs_external_userspace) for my custom keyboard keymaps. Firmware is built automatically on push via GitHub Actions and published to the **Releases** tab.

## Keyboards

### GMMK Pro Rev1 ISO (`gmmk/pro/rev1/iso:picardas`)

- Hold rotary knob for `_FN` (tap mutes, twist adjusts volume).
- Hold Caps Lock for native macOS `Fn` / Globe (`0xFF/0x03`, ignored on Windows); tap for Caps Lock.
- Spoofs Apple Wired ISO (`0x05AC:0x0250`) via [patches/apple_fn.patch](patches/apple_fn.patch) with NKRO intact (tools matching Glorious's VID/PID won't detect it as a GMMK Pro, and macOS defaults `F1–F12` to media keys).
- Auto-detects macOS (`OS_DETECTION`) to type UK PC legends under macOS `British` (Windows untouched; manual toggle on `FN + M`).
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

## Credits

- Apple `Fn` / Globe approach inspired by [fauxpark's QMK Apple Fn gist](https://gist.github.com/fauxpark/010dcf5d6377c3a71ac98ce37414c6c4) and [HVR88/qmk_bits](https://github.com/HVR88/qmk_bits).
