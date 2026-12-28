# HamSpot VNA

**An antenna-first, landscape firmware for the 2.8-inch NanoVNA-H.**

HamSpot VNA is an independent, free and open-source derivative of **DipStick Lite** by Dude Tested and Friends, based on NanoVNA-D and the original NanoVNA. It is designed to make checking and tuning antennas in the field quicker and easier, with large SWR readings, a two-page touch launcher, saved calibration status and commonly used amateur radio bands close at hand.

**[Download the latest stable Smith edition](https://github.com/guns4america/hamspot-vna/releases/latest)** · [All releases](https://github.com/guns4america/hamspot-vna/releases) · [Report a problem](https://github.com/guns4america/hamspot-vna/issues) · [Credits and licenses](NOTICE.md) · [Changelog](CHANGELOG-HamSpot.md)

## Hardware compatibility

| Device | HamSpot VNA status |
|---|---|
| 2.8-inch NanoVNA-H with STM32F072 and verified 128 KiB flash | Target of the released Smith firmware |
| SeeSii-branded 2.8-inch NanoVNA-H | Tested by the project owner; individual clones may differ |
| NanoVNA-H with only 64 KiB usable flash | Not supported. Do not flash this binary |
| NanoVNA-H4 (4-inch), NanoVNA-F, V2/V3, LiteVNA and other designs | Not supported by these HamSpot VNA release binaries |

Check the actual board, processor, usable flash capacity and display before installing; a similar-looking enclosure is not sufficient. Some clones report a smaller memory size than their physical chip may provide. Do not assume that the upper flash is reliable or bypass a programmer's capacity check without independently verifying the device. The published firmware uses a 128 KiB layout: 96 KiB for program code, and 32 KiB for calibration and settings.

Only the **Smith edition** is currently maintained and released. It includes the Smith chart but not SD-card functionality. The firmware is not a hardware upgrade and does not extend the instrument's calibrated RF performance.

## Screenshots

Screens rendered by the firmware's PC simulator at 320 × 240 pixels. The numerical readings are simulated examples, not measured antenna or filter performance.

| Home | More tools |
|---|---|
| ![HamSpot VNA home launcher](doc/hamspot/home.png) | ![Second launcher page with Filter S21](doc/hamspot/more-tools.png) |
| **Antenna SWR** | **2m / 70cm** |
| ![SWR dashboard, sweep minimum and target marker](doc/hamspot/swr.png) | ![Dual-band scan status](doc/hamspot/dual-band.png) |
| **Tune mode** | **Smith chart** |
| ![Live SWR and impedance in Tune mode](doc/hamspot/tune.png) | ![Smith chart and impedance](doc/hamspot/smith.png) |
| **All-band scan** | **Calibration ranges** |
| ![Multi-band result grid](doc/hamspot/multi-band.png) | ![S11 calibration range selection](doc/hamspot/calibration.png) |
| **S21 calibration** | **S21 filter measurement** |
| ![Filter isolation calibration step](doc/hamspot/filter-calibration.png) | ![S21 transmission graph with saved calibration](doc/hamspot/filter-s21.png) |

## Functions

### Home

| Tool | What it does |
|---|---|
| **SWR** | Live antenna check. Shows the lowest sampled SWR inside the selected amateur band, its frequency, SWR at the selected target, the minimum across the complete sweep, and the 2:1 SWR bandwidth when measurable. |
| **All Bands** | Runs separate preset sweeps across the 16 amateur bands (160m through 23cm). Select All, Favorites or 2m/70cm. Each tile shows the sweep's minimum SWR or a high/open/no-calibration status. Bands without a covering calibration are skipped. Tap a result to investigate its band. |
| **2m / 70cm** | A dedicated two-band scan for dual-band antennas and handheld whips. Uses the same calibrated scan engine, with larger, separate result tiles. |
| **Favorites** | Keep a selection of frequently used amateur bands. Tap EDIT, select bands, then DONE to save. Preferences survive power cycling; All Bands can scan just your favorites. |
| **Tune** | A continuously updated single-frequency SWR reading, impedance (R + jX), best-seen SWR and visual meter. Tap the frequency to enter another value, and use the jog or +/− controls to adjust with the chosen step. |
| **Calibrate** | Guided one-port OPEN / SHORT / LOAD calibration, saved by frequency range. Green indicators identify available saved calibrations and amber indicators identify missing ones. |

### More tools

| Tool | What it does |
|---|---|
| **Smith** | Displays the reflection coefficient on a Smith chart, with impedance, SWR and inductive/capacitive indication at the target. Useful for matching networks and antenna tuning. |
| **SWR Chart** | A larger sweep graph with a movable marker and marker frequency and SWR readouts. |
| **Custom** | Enter your own start and stop frequencies. The custom antenna calibration has its own slot. Changing a calibrated custom range can replace that slot, so read the confirmation prompt. |
| **Cable Check** | Estimates coax length and open/short condition using the selected cable velocity factor. Use a disconnected feedline with the far end as directed on screen. Results depend on correct calibration, cable properties and the available frequency range. |
| **Coax Test** | Estimates characteristic impedance (Z0) from open and short measurements. Enter the known physical cable length to also estimate velocity factor. |
| **HF Overview** | A broad 1.5–31 MHz sweep and approximate HF band minima. Useful for finding potential resonance regions; use individual band sweeps for finer resolution. |
| **Filter S21** | Measures forward transmission between the two ports: insertion loss, attenuation and filter response in dB. Choose a range, perform isolation and through calibration, connect the device under test, then move the marker across the graph. One S21 calibration profile is stored separately from the S11 antenna slots. |

The gear in the top-right opens settings: generator selection (Si5351/MS5351/SWC5351), screen flip, jog direction, power-on home/last-band behavior, ITU region, PC connection, touch calibration, firmware update/DFU and About. Both the touch screen and the jog control are supported.

### Finding a resonance outside the band

A low SWR outside an amateur band is not the same as a low SWR inside the band. HamSpot VNA distinguishes **BAND MIN SWR** from **SWEEP MIN** and flags minima at the low/high sweep edge. Tap **SPAN** below the graph to select Normal, 2×, 5× or Wide. Expansion is restricted to the saved calibration range. **FIND DIP (TAP)** can automatically expand the search when an appropriate minimum is present.

The SWR graph uses a 1:1–4:1 display scale, with a 2:1 reference; readings beyond the plot scale are clipped visually. SWR colors are green at or below 1.5:1, amber above 1.5:1 through 2:1 and red above 2:1 when calibrated. A bandwidth value followed by `+` is limited by the sweep edge, not a complete measured bandwidth.

## Calibration

Perform your own calibration using suitable standards at the reference plane where the antenna or device under test will connect. Recalibrate after changing cables, adapters, measurement conditions, generator settings or frequencies beyond the saved range, and recheck against a known 50 Ω load before trusting measurements.

**Never connect a transmitting radio or a powered RF source to the NanoVNA ports.** It is a low-power test instrument, not an inline transmitter SWR meter.

### S11: antenna measurements (PORT 1 / CH0)

1. Use the home **Calibrate** tile, choose a frequency range, and select START.
2. Follow the OPEN, SHORT and LOAD prompts at PORT 1 (S11), one standard at a time. Press MEASURE for each. If a standard is rejected, check the connection and retry.
3. After LOAD, the firmware saves and verifies the calibration. Confirm the calibrated/saved status before measuring.
4. Back at SWR, select a band, remove the standards and attach the antenna. Bands covered by the saved range recall their S11 calibration automatically.

| Calibration slot | Frequency coverage |
|---|---:|
| HF ALL | 1.5–31 MHz |
| VHF/UHF | 45–475 MHz |
| LoRa/33cm | 800–1,000 MHz |
| ADS-B/23cm | 940–1,300 MHz |
| Custom | User-defined range |

The home Calibrate tile counts the four preset ranges; the separate custom slot is not included in its 4/4 indicator. A saved range is not a guarantee of accuracy: the instrument's operating conditions and calibration setup matter.

### S21: filter and insertion loss measurements (PORT 1 → PORT 2)

1. Open **More tools → Filter S21**. Use RANGE to choose the desired start and stop frequencies.
2. If **S21 CAL NEEDED** appears, disconnect the DUT and any through connection between the ports. Use appropriate matched terminations for the isolation measurement when available. Press **ISOLATE**.
3. Connect the two ports together using the through connection at the intended reference planes. Press **THRU**. If the connection is too weak, check the cable and retry.
4. When the calibration succeeds, **CAL SAVED** confirms the profile was written. **CAL ACTIVE** means it is usable in RAM but was not saved.
5. Insert the passive filter, cable or other appropriate DUT between the two ports and press MEASURE. Tap the graph or use the jog control to move the marker and read transmission in dB.
6. On reopening Filter S21, the last saved profile is recalled. Narrower ranges inside its coverage can reuse it if the generator and output-power settings match. An uncovered range needs a fresh calibration. From the measurement graph, use RECAL to perform a new calibration.

S21 calibration is persistent from v0.7.1, with a separate checksum-validated record. Normal settings changes preserve the record; a new successful S21 calibration replaces the previous S21 profile. The five S11 slots are not used for it. Do not interrupt power during a calibration or settings save.

Near 0 dB indicates low insertion loss; −6 dB is approximately 6 dB loss. The graph is drawn from 0 to −80 dB, with the actual marked value reported separately. This is a transmission response tool, not an automatic filter cutoff or 3 dB bandwidth calculator.

## Download, backup, install and recovery

The current stable version is **0.7.5 Smith**, tested by the project owner on real hardware. This release restores USB recognition and measurement communication with HamSpot on Android. All firmware versions and SHA-256 checksums are available on the [releases page](https://github.com/guns4america/hamspot-vna/releases). No GitHub account is needed to download the binaries.

**Important:** install only on a compatible 2.8-inch STM32F072 NanoVNA-H with verified 128 KiB flash. Charge the battery, use a reliable USB data cable and back up the whole original image, including settings and calibrations. Never flash an H4 or other model's file, erase the whole chip, or change option bytes. Keep the backup somewhere safe.

### DFU installation (PC)

1. Download the Smith `.bin` from the [latest release](https://github.com/guns4america/hamspot-vna/releases/latest) and verify its SHA-256.
2. Enter DFU update mode. On HamSpot VNA, select **Settings → Firmware** twice. From the stock firmware, use its DFU menu or the documented hardware recovery method for your exact board. The display typically stays dark in DFU.
3. Install [dfu-util](https://dfu-util.sourceforge.net/) for your platform and verify the target with `dfu-util -l`. Look for STM32 DFU device `0483:df11` with the appropriate internal-flash target.
4. With the **verified 128 KiB unit**, make a complete backup (read operation):

   ```sh
   dfu-util -d 0483:df11 -a 0 -s 0x08000000:131072 -U nanovna-h-backup.bin
   ```

   Verify that the backup exists and is 131,072 bytes. A successful read alone cannot prove that a clone's upper flash is independent or reliable.
5. Flash the current binary, replacing the filename if installing another release:

   ```sh
   dfu-util -d 0483:df11 -a 0 -s 0x08000000:leave -D HamSpot-VNA-0.7.5-Smith.bin
   ```

6. Wait for programming to finish. Power cycle, check the generator and screen settings, verify calibration status and test with known standards before using the instrument.

On Windows, if DFU is detected by the operating system but inaccessible to dfu-util, use the appropriate USB driver for the **STM32 BOOTLOADER** device only. STM32CubeProgrammer can also be used on supported devices with enough reported internal flash; program at `0x08000000` without full-chip erase or option-byte modifications.

If the firmware does not start, use the board-specific DFU recovery method and restore the known-good backup using the correct address and target. Recovery depends on the hardware and the availability of a valid backup. Previous HamSpot VNA builds remain available in [All releases](https://github.com/guns4america/hamspot-vna/releases).

## HamSpot Android integration

HamSpot VNA retains the NanoVNA USB serial command interface for compatible host programs. In v0.7.5, the project owner confirmed Android USB CDC recognition (0483:5740), a 101-point S11 read, continuous sweeping and disconnect/reconnect on a Pixel. The release also includes the relevant DipStick Lite 0.19 test 1 USB and startup stability fixes. HamSpot for Android supports connecting to compatible NanoVNA hardware over USB OTG for VNA measurements, charts and firmware programming on supported devices. The firmware remains usable independently of the Android app; app-specific features depend on the installed app version and USB compatibility.

The aim is to keep frequently used measurements on the instrument and use the larger phone display for advanced analysis. Automatic filter cutoff and 3 dB bandwidth calculation are not implemented in this firmware release.

## Build from source

Source for every released binary is available at its Git tag. The release binaries are built locally on a development PC; GitHub Actions are not required for building or publishing HamSpot VNA.

Install GNU Make, the ARM GNU embedded toolchain (`arm-none-eabi-gcc`; release 0.7.5 used GCC 16.2.0 with newlib-nano), and the usual shell/build utilities. On Windows the project uses MSYS2 UCRT64.

```sh
git clone https://github.com/guns4america/hamspot-vna.git
cd hamspot-vna
git checkout v0.7.5
make -j4 TARGET=F072 SMITH=1 HAMSPOT=1 USE_LTO=yes \
  VERSION=hamspot-vna-0.7.5-usb-preview BUILDDIR=build_hamspot_smith
```

The output is `build_hamspot_smith/H.bin`. The exact tested stable binary retains the internal `0.7.5-usb-preview` version string; no binary was rebuilt when it was promoted. Build time is embedded, so a later build is not necessarily byte-identical even with the same source and toolchain.

The F072 memory allocation uses 98,304 program bytes; v0.7.5 is 97,956 bytes, leaving 348 bytes. Link-time and size optimization are enabled for HamSpot builds except for the four USB/CDC translation units, which use upstream `-Os` with LTO disabled. This verified setting is the default for F072 HamSpot builds (`USB_NATIVE=1`). Do not expand the linker flash region into the settings/calibration storage.

### Simulator

```sh
cd tools/sim
gcc -O1 -g -w -DHAMSPOT_VNA -DDT_LITE_SMITH -o hamspot_sim dtl_sim.c -lm
./hamspot_sim
gcc -O1 -g -w -o dtl_sim_baseline dtl_sim.c -lm
./dtl_sim_baseline --check lite_golden.txt
```

HamSpot-specific UI, calibration and scan tests run with simulated RF data and flash behavior. These tests supplement, rather than replace, hardware validation. The underlying DipStick source and its other targets remain in the repository as inherited code, not supported HamSpot VNA release products.

| Source file | Role |
|---|---|
| `vna_modules/hamspot_landscape.c` | HamSpot launcher, landscape layouts, wider sweeps, dual/multi-band scan, S21 UI |
| `vna_modules/dtl_ui.c` | Shared Lite screens, navigation, calibration and settings |
| `vna_modules/dt_analyzer.c` | RF analysis, band presets and calibration lookup |
| `data_storage.c` | Flash settings, calibration slots, persistent favorites and S21 profile |
| `tools/sim/dtl_sim.c` | UI and RF simulation regression tests |

## Known limitations and support

- Designed for the tested 2.8-inch NanoVNA-H, not all VNA models or clones.
- Standard sweeps use 101 points. A wide sweep has less frequency resolution than a narrow one; narrow the range to resolve sharp filter features or antenna dips.
- A saved calibration is only trustworthy for its frequency coverage and measurement setup.
- One persistent S21 profile; the Smith build does not include SD card support.
- The firmware changes the interface and workflow, not the device's inherent RF accuracy, dynamic range or hardware frequency limitations.

Please [open an issue](https://github.com/guns4america/hamspot-vna/issues) with firmware release, board/model, usable flash capacity if known, a description of the measurement setup and the observed behavior. Remove serial numbers or other personal information from screenshots and logs.

## Credits and license

HamSpot VNA is a derivative of these projects, not an official firmware from their maintainers:

- **[DipStick / DipStick Lite](https://github.com/HamRadioDude/NanoVNA-DipStick)** — Dude Tested (HamRadioDude) and Friends, including the many original contributors and hardware testers. [Dude Tested on YouTube](https://www.youtube.com/@DudeTested).
- **[NanoVNA-D](https://github.com/DiSlord/NanoVNA-D)** — DiSlord (Dmitry) and contributors.
- **[Original NanoVNA](https://github.com/ttrftech/NanoVNA)** — edy555 (Tomohiro Takahashi), ttrftech, and contributors.
- **[NanoAnalyzer](https://github.com/pcpackrat/NanoAnalyzer)** — pcpackrat, credited by upstream for power-on band and preset ideas.

The original [DipStick README and full acknowledgments](README-DipStick.md) are preserved verbatim, along with the [original NanoVNA-D README](doc/README-NanoVNA-D.md), source headers, Git history, upstream changelogs and third-party notices. The archived upstream documentation describes upstream hardware/builds and is not a HamSpot installation guide.

HamSpot VNA's landscape interface, icons, added scan tools and S21 storage changes are maintained by the HamSpot VNA project at [guns4america/hamspot-vna](https://github.com/guns4america/hamspot-vna). See [NOTICE.md](NOTICE.md) for attribution, modification history and third-party licenses.

The firmware is distributed under the **GNU GPL version 3 or later**, as identified in the existing source headers; see [LICENSE](LICENSE). Bundled third-party code and fonts retain their applicable licenses. See [font licenses](vna_modules/FONTS-LICENSE.md) and [ChibiOS license](ChibiOS/license.txt). Corresponding source, build files and the exact release tags are available in this repository.

Free software, supplied without warranty. Use at your own risk. HamSpot VNA is not affiliated with the original project maintainers, NanoVNA manufacturers or RigExpert.

73!
