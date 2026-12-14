# Firmware unit tests

Host-side tests for the firmware modules that do not depend on timing:
`mode.c`, `channels.c`, `sr.c`, `eeprom.c`, `ad5683.c`, `battmon.c` and
`quadrature.c`. They build the firmware sources unchanged against stand-ins
for the Pico SDK, so they need only CMake and a C compiler for the host, not
the Pico SDK or a board.

- `stubs/` replaces the SDK headers the modules include (`pico/stdlib.h`,
  `hardware/*.h`) and the headers pioasm generates (`spi.pio.h`,
  `quadrature.pio.h`).
- `fakes.c` implements them. GPIO writes drive a model of the 16 × 74HC595
  chain and the two source-select lines; I2C reads come from an EEPROM image
  the test fills in; the PIO TX FIFO keeps the last DAC frame.
- `test_*.c` hold the tests, and `run_tests.c` runs them all. `test.h` is the
  whole harness: a few `CHECK` macros.

`main.cpp` and `oled.cpp` are not covered: they need the multicore, timer and
display code.

## Build and run

```
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

With Visual Studio's generator, add `--config Debug` to the build and `-C Debug`
to ctest, or run `build/Debug/firmware_tests.exe` directly. The program prints
one line per test and returns non-zero if any test fails.

## Screen images for the manual

The same build makes `render_screens`, which runs the real `oled.cpp` and the
Adafruit GFX font code on the host and writes each screen as a PBM file. Only
the panel driver is replaced (`stubs/Adafruit_SH110X.h`). The screens it draws
are listed in `render_screens.cpp`. To update the manual's images:

```
build/Debug/render_screens build/screens
python make_screen_images.py build/screens ../../manual/images
```

`make_screen_images.py` needs Pillow.

## Adding a test

Write a `static void test_...(void)` in the relevant `test_*.c`, using
`CHECK`, `CHECK_EQ_INT`, `CHECK_EQ_STR` or `CHECK_NEAR`, and add it to that
file's table at the bottom. Call `fake_reset()` at the start of any test that
touches the hardware fakes.
