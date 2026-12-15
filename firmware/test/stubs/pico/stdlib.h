// Host stand-in for the Pico SDK's pico/stdlib.h. Declares only what the
// firmware modules under test use. The definitions are in fakes.c.
#pragma once

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef unsigned int uint;
typedef volatile uint32_t io_rw_32;
typedef void (*irq_handler_t)(void);

#define __time_critical_func(f) f

#define GPIO_IN 0
#define GPIO_OUT 1

enum gpio_function { GPIO_FUNC_SPI = 1, GPIO_FUNC_I2C = 3, GPIO_FUNC_SIO = 5 };
enum gpio_override { GPIO_OVERRIDE_NORMAL = 0, GPIO_OVERRIDE_INVERT = 1 };

#define PICO_ERROR_GENERIC (-1)

void gpio_init(uint gpio);
void gpio_set_dir(uint gpio, bool out);
void gpio_put(uint gpio, bool value);
bool gpio_get(uint gpio);
void gpio_set_outover(uint gpio, uint value);
void gpio_set_function(uint gpio, uint fn);
void gpio_pull_up(uint gpio);

void sleep_us(uint64_t us);
void sleep_ms(uint32_t ms);

#ifdef __cplusplus
}
#endif
