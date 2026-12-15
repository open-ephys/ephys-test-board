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

## Unit tests

Host-side unit tests are in [`test/`](test/README.md). They need only CMake and
a host C compiler, not the Pico SDK or a board.

## License

The firmware is licensed under the GNU General Public License, version 3 or
later ([`LICENSE`](LICENSE)). The Adafruit display library in
`Adafruit_SH110x` keeps its BSD license. See the repository's
[`LICENSE.md`](../LICENSE.md) for the license of the hardware.
