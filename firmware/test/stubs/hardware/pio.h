// Host stand-in for hardware/pio.h. A PIO is a plain struct whose TX FIFO
// registers record the last word written.
#pragma once
#include "pico/stdlib.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct pio_hw {
    io_rw_32 txf[4];
    io_rw_32 rxf[4];
} pio_hw_t;
typedef pio_hw_t *PIO;

extern pio_hw_t fake_pio0, fake_pio1;
#define pio0 (&fake_pio0)
#define pio1 (&fake_pio1)

typedef struct pio_program { int unused; } pio_program_t;

uint pio_add_program(PIO pio, const pio_program_t *program);
bool pio_sm_is_tx_fifo_full(PIO pio, uint sm);
bool pio_sm_is_rx_fifo_empty(PIO pio, uint sm);

#ifdef __cplusplus
}
#endif
