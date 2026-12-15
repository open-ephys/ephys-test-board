# General purpose, automated electrophysiology test board

The ESG128 (Ephys Signal Generator 128) generates test signals and routes them
to the inputs of an electrophysiology headstage, to check that every channel is
connected, has the expected gain, and is free of crosstalk. It has 128 test
channels and runs standalone from a battery, set up with one knob and an OLED
display. A plug-in module for each headstage type connects the board to the
headstage's inputs.

- [`manual`](manual/manual.md): user manual
- [`firmware`](firmware/README.md): RP2040 firmware
- [`pcb`](pcb): KiCad schematic and PCB layout
- [`case`](case/README.md): enclosure and its assembly instructions
- [`spice`](spice): circuit simulations

## License

This repository is dual licensed; see [LICENSE.md](LICENSE.md).

- **Hardware and documentation** (everything outside `firmware`):
  [CC BY-NC-SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0).
  Commercial products based on the hardware need a separate agreement with
  Open Ephys.
- **Firmware** (`firmware`): [GNU General Public License, version 3 or
  later](firmware/LICENSE). Third-party code in the firmware keeps its own
  license.
