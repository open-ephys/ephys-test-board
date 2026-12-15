# License

This repository is dual licensed. The hardware and its documentation are
licensed under CC BY-NC-SA 4.0, and the firmware under the GNU General Public
License, version 3 or later.

## Hardware and documentation

Everything in this repository except the `firmware` directory, including the
schematics, PCB layout, case, simulations, and manual, is licensed to Open
Ephys under CC BY-NC-SA 4.0. To view a copy of this license, visit
https://creativecommons.org/licenses/by-nc-sa/4.0

The creation of commercial products using the hardware documentation in this
repository is not permitted without an explicit, supplementary agreement
between the Licensor and the Licensee. Please get in touch if you are
interested in commercially distributing this tool.

## Firmware

The firmware in the `firmware` directory is free software: you can
redistribute it and/or modify it under the terms of the GNU General Public
License as published by the Free Software Foundation, either version 3 of the
License, or (at your option) any later version. The full text is in
`firmware/LICENSE`.

The firmware is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.

Third-party code in the firmware keeps its own license:

- `firmware/Adafruit_SH110x`: Adafruit display and graphics libraries, BSD
  license (`firmware/Adafruit_SH110x/license.txt`)
- The Raspberry Pi Pico SDK, which the firmware is built against: BSD
  3-Clause license
