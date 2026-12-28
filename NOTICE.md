# Attribution and license notices

HamSpot VNA is an independent modified distribution of DipStick Lite for the 2.8-inch NanoVNA-H. It preserves the original source history and notices. No endorsement by upstream maintainers, hardware makers or other projects is implied.

## Upstream projects

| Project | Credit | Source |
|---|---|---|
| DipStick / DipStick Lite | Dude Tested (HamRadioDude) and Friends | https://github.com/HamRadioDude/NanoVNA-DipStick |
| NanoVNA-D | DiSlord (Dmitry) and contributors | https://github.com/DiSlord/NanoVNA-D |
| NanoVNA | edy555 / Tomohiro Takahashi (ttrftech) and contributors | https://github.com/ttrftech/NanoVNA |
| NanoAnalyzer | pcpackrat — ideas acknowledged by upstream for power-on band and CB/23cm presets | https://github.com/pcpackrat/NanoAnalyzer |

We gratefully acknowledge all upstream code contributors, documentation authors, hardware testers and supporters. The [original DipStick README](README-DipStick.md) is retained verbatim, including its detailed acknowledgments and credits. The [original NanoVNA-D README](doc/README-NanoVNA-D.md) is also preserved. Consult the linked upstream repositories for their independent releases, current documentation and support.

## HamSpot modifications

The HamSpot VNA project (https://github.com/guns4america/hamspot-vna) modifies the upstream firmware; it does not claim authorship of the inherited RF measurement engine, calibration algorithms or original tools. The following records the significant changes by public release, as of 2026-12-28:

| Release | Changes |
|---|---|
| v0.4 (commit `6eeccb7`) | Landscape-oriented antenna workflow, redesigned SWR and Tune screens, icon launcher, Smith edition |
| v0.6.1 (tag `v0.6.1`) | Two launcher pages, all-band/favorite scanning, persistent favorites, direct dual-band 2m/70cm scanning, improved labels and calibration status |
| v0.7 (tag `v0.7`) | Direct SWR span control, wider sweeping/Find Dip controls retained, S21 filter transmission measurement and guided session calibration |
| v0.7.1 (tag `v0.7.1`) | Separate persistent S21 calibration profile in the settings page; flash-usage optimization and preservation of firmware symbol contracts |
| v0.7.5 (tag `v0.7.5`) | Restored Android USB enumeration and measurement communication by compiling the USB/CDC stack without LTO; incorporated relevant DipStick Lite 0.19 test 1 stability fixes |

The v0.7.5 upstream USB shell and startup hardening changes were contributed by **RaveOfTheWaves** (upstream commits [d20f70c](https://github.com/HamRadioDude/NanoVNA-DipStick/commit/d20f70c275a16aa324f289427987d6455a4453eb) and [c1fc925](https://github.com/HamRadioDude/NanoVNA-DipStick/commit/c1fc92588e8559b6f877d8aac615189ad3ee8acc)); thanks to Dude Tested, Friends and the reporters of issues #198 and #268. HamSpot independently diagnosed the compiler-related enumeration regression and validated the USB build setting.

The complete change history and corresponding source are in Git and in the individual release tags. HamSpot-specific modifications are distributed under the same GNU GPL terms as the upstream firmware. Original authorship and copyright notices in source files remain in place.

## Software and third-party components

- [GNU General Public License version 3](LICENSE): the firmware source headers specify GPL version 3 or later. The corresponding source and build scripts for each binary are available in its tagged revision. The license permits redistribution and modification under its terms; no warranty is provided.
- [ChibiOS](ChibiOS/license.txt): the inherited RTOS code and its license documentation remain in the repository. See individual source headers for applicable terms.
- [Font licenses](vna_modules/FONTS-LICENSE.md): the upstream project credits Atkinson Hyperlegible regular/bold (Copyright 2020 Braille Institute of America, Inc., SIL Open Font License 1.1) and the DejaVu Sans Ohm sign (Bitstream Vera/DejaVu license). The full existing notices describe the modified bitmap fonts and reserved font names.
- [libusb notice](tools/windows-kit/libusb-COPYING.txt): retained with the upstream Windows-kit tooling, not a claim that a separate libusb program is embedded in the HamSpot firmware.

The upstream license files, source headers, font notices, and historical acknowledgments are retained unchanged. Notices here summarize the origin of the software; consult the actual license text for terms.

## Source and downloads

- Source: https://github.com/guns4america/hamspot-vna
- Releases and matching source tags: https://github.com/guns4america/hamspot-vna/releases
- Current instructions: [HamSpot VNA README](README.md)

The standalone Smith binaries are third-party firmware for the specified compatible NanoVNA-H hardware only. Use at your own risk.
