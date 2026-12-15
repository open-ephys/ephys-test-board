// Host stand-in for the header pioasm generates from spi.pio.
#pragma once
#include "hardware/pio.h"

#ifdef __cplusplus
extern "C" {
#endif

extern const pio_program_t spi_cpha1_cs_program;

void pio_spi_cs_init(PIO pio, uint sm, uint prog_offs, uint n_bits, float clkdiv,
                     bool cpha, bool cpol, uint pin_cs, uint pin_mosi, uint pin_miso);

#ifdef __cplusplus
}
#endif
