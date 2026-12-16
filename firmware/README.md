# ESG128 firmware

Firmware for the RP2040 on the ESG128 (Ephys Signal Generator 128). It reads
the knob, draws the menu on the OLED, routes the test signal to the selected
channels through the shift registers and analog switches, and generates the
test waveforms with the AD5683R DAC. The user manual is in
[`../manual/manual.md`](../manual/manual.md).

## Building

The firmware uses Pico SDK 2.1.0 and the Arm GNU toolchain 13.3.Rel1. The
easiest way to get both is the Raspberry Pi Pico extension for VS Code: open
this folder and use its Compile command. `CMakeLists.txt` picks up the SDK and
toolchain the extension installs under `~/.pico-sdk`.

From the command line, with the SDK installed (or `PICO_SDK_PATH` set):

```
cmake -S . -B build -G Ninja
cmake --build build
```

The build writes `build/ephys-tester.uf2` (and `.elf`, `.bin`, `.hex`). It is a
Release build by default.

## Loading

Put the RP2040 in its USB bootloader and copy `ephys-tester.uf2` to the
`RPI-RP2` drive that appears, or use `picotool load -x build/ephys-tester.uf2`.
The firmware links `pico_bootsel_via_double_reset`, so resetting the RP2040
twice within 200 ms enters the bootloader.

## Board revision

The splash screen shows the board's PCB revision at the top right, if it was
set when the board was programmed. It is stored in the firmware image, empty
by default, and holds up to 4 characters. Set it in the UF2 file before
loading it, or on a board in BOOTSEL mode, with picotool 2.1.0 or later:

```
picotool config -s board_rev G build/ephys-tester.uf2
picotool config -s board_rev G
```

`picotool config` with no `-s` shows the current value.

## Version

The firmware version comes from git: CMake runs
`git describe --tags --match "fw-v*" --dirty` when it configures the build.

- A build of a tagged commit, for example `fw-v1.1.0`, gets version `1.1.0`.
- A later commit gets git's suffix, for example `1.1.0-3-gabc1234`, and
  `-dirty` when there are uncommitted changes.
- A commit with no `fw-v` tag in its history gets `0.0.0` and the commit, for
  example `0.0.0-gabc1234`.
- Without git, for example from a zip download, the version is
  `0.0.0-unknown`.

CMake reads git only when it configures. It configures again by itself after a
commit or a checkout, but not after a new tag or a change to the working tree:
run `cmake -S . -B build` again for those.

The splash screen shows a short form at the top left: `v1.1.0`, `v1.1.0+3` for
three commits after the tag, `v?abc1234` for a commit with no `fw-v` tag, `v?`
without git, and a trailing `*` for uncommitted changes.
`picotool info` shows the full version, from a board in BOOTSEL mode or from a
file:

```
picotool info build/ephys-tester.uf2
```

## Releases

To release the firmware, tag the commit `fw-vMAJOR.MINOR.PATCH` and push the
tag. Use an annotated tag; its message becomes the release notes:

```
git tag -a fw-v1.1.0 -m "Release notes"
git push origin fw-v1.1.0
```

The `fw-v` prefix keeps firmware tags apart from the hardware's `rev-*` tags.
The push runs the [firmware release
workflow](../.github/workflows/firmware-release.yml), which builds the firmware
from a clean checkout with Pico SDK 2.1.0 and toolchain 13.3.Rel1, runs the
host tests, checks that the version equals the tag, builds the user manual
with pandoc 3.14 and Typst 0.15.1, and creates a release named
"Firmware v1.1.0" with `ephys-tester.uf2` and `esg128-user-manual.pdf`
attached. The tag does not need a version bump anywhere in the source, but
update the firmware version in the manual's subtitle (`manual/manual.md`)
before tagging a new minor or major version.

## Unit tests

Host-side unit tests are in [`test/`](test/README.md). They need only CMake and
a host C compiler, not the Pico SDK or a board.

## License

The firmware is licensed under the GNU General Public License, version 3 or
later ([`LICENSE`](LICENSE)). The Adafruit display library in
`Adafruit_SH110x` keeps its BSD license. See the repository's
[`LICENSE.md`](../LICENSE.md) for the license of the hardware.
