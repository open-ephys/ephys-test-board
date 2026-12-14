// Host stand-in for the header pioasm generates from quadrature.pio.
// pio_quadrature_init records the counter and handler so a test can drive the
// decoder by writing the counter and calling the handler, as the DMA IRQ would.
#pragma once
#include "hardware/pio.h"

#ifdef __cplusplus
extern "C" {
#endif

extern const pio_program_t quadrature_decoder_program;

void pio_quadrature_init(PIO pio, uint sm, uint enc_a, int *dma_chan,
                         volatile uint32_t *counter, irq_handler_t dma_handler);
void dma_channel_acknowledge_irq0(uint channel);
void dma_channel_start(uint channel);

#ifdef __cplusplus
}
#endif
