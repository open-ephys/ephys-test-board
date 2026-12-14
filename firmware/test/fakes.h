// Fake hardware behind the stub SDK headers, with hooks for the tests.
#pragma once

#include <stdbool.h>
#include <stdint.h>

#define FAKE_NUM_GPIO 30
#define FAKE_EEPROM_SIZE 8192 // 64 kbit

// Reset every fake to its power-on state.
void fake_reset(void);

// GPIO: the level on the pad, after output inversion. Pins that are not
// outputs read low, like the RP2040's default pull-down.
bool fake_gpio_pad(uint32_t gpio);

// Shift register chain (16 x 74HC595) driven by SR_SER/SRCLK/RCLK/nSRCLR.
// True if output `ch` is low, which closes that channel's switch.
bool fake_sr_channel_connected(int ch);
int fake_sr_num_connected(void);
// Largest number of channels connected at any latch since fake_reset() or
// fake_clear_history().
int fake_sr_max_connected_seen(void);
// True if both source selects (nDAC_SEL, nEXT_SEL) were ever driven low at
// the same time since fake_reset() or fake_clear_history().
bool fake_sources_both_low_seen(void);
void fake_clear_history(void);

// EEPROM on the module.
extern uint8_t fake_eeprom[FAKE_EEPROM_SIZE];
extern bool fake_module_present; // Drives MODULE_DETECT
extern bool fake_i2c_fail;       // Make every I2C transfer fail

// ADC
extern uint16_t fake_adc_value;

// Quadrature decoder: what quad_init() handed to pio_quadrature_init().
extern volatile uint32_t *fake_quad_counter;
extern void (*fake_quad_handler)(void);
