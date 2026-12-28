# HamSpot VNA release history

## v0.7.5 — 2026-12-28

- Fixed USB enumeration freezes on the 2.8-inch NanoVNA-H in HamSpot builds. Compile `usbcfg.c`, `hal_usb.c`, `hal_usb_lld.c` and `hal_serial_usb.c` with `-Os` and without LTO; preserve size optimization for the rest of the firmware.
- Incorporated the relevant DipStick Lite 0.19 test 1 USB shell timeouts, thread handoff locking, shared-ADC serialization, I2C and DSP wait bounds, and initial screen-render fix. Credit: RaveOfTheWaves and the DipStick contributors ([#198](https://github.com/HamRadioDude/NanoVNA-DipStick/issues/198), [#268](https://github.com/HamRadioDude/NanoVNA-DipStick/issues/268)).
- Preserved HamSpot measurement tools and the existing S11/S21 calibration storage layout.
- Hardware validation on one project-owner NanoVNA-H and Pixel: CDC enumeration, 101-point S11 read, continuous sweeping, disconnect and reconnect passed. Other devices and host configurations were not retested.
- Smith binary: 97,956 bytes (348 bytes free in the 96 KiB program region). The release is the exact tested preview image, with its internal preview version string retained.

## Earlier versions

See the [release history](https://github.com/guns4america/hamspot-vna/releases) and [attribution](NOTICE.md) for earlier HamSpot releases. The inherited DipStick changelog is retained separately.
