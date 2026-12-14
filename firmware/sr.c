#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "sr.h"
#include "ephys-tester.h"

// TODO: This delay may not even been needed
#define BB_SETTLE_USEC 1

// TODO: All this bit banging should probably be moved to PIO1
// Make a pin an output that starts at the given level. gpio_init() sets the
// output level to 0, so the level is set before the output is enabled.
static void sr_gpio_init_out(uint gpio, bool value)
{
    gpio_init(gpio);
    gpio_put(gpio, value);
    gpio_set_dir(gpio, GPIO_OUT);
}

// NB: None of these pins has an external pull resistor, so each is given a
// defined level as it becomes an output: both signal sources disconnected,
// the registers not cleared (a cleared register connects its channel), and
// the clocks idle. The caller must then shift in the disconnected state with
// sr_update(), which also latches it, replacing the power-up contents of the
// output registers.
int sr_init()
{
    // Disconnect both signal sources
    sr_gpio_init_out(nDAC_SEL, 1);
    sr_gpio_init_out(nEXT_SEL, 1);

    // Shift register control
    sr_gpio_init_out(SR_nSRCLR, 1);
    sr_gpio_init_out(SR_SRCLK, 0);
    sr_gpio_init_out(SR_RCLK, 0);

    // High -> ground channel, Low -> tie to signal. The output is inverted,
    // so writing 0 holds the pad high.
    gpio_init(SR_SER);
    gpio_set_outover(SR_SER, GPIO_OVERRIDE_INVERT);
    gpio_put(SR_SER, 0);
    gpio_set_dir(SR_SER, GPIO_OUT);

    return 0;
}

int sr_update(sr_bit_arr_t const *bit_arr)
{
    // Shift bits into shift register
    gpio_put(SR_RCLK, 0);
    sleep_us(BB_SETTLE_USEC);

    int total_bits = 8 * sizeof(sr_bit_arr_t);

    for (int i = total_bits - 1; i >= 0; i--) { // MSB first -- this is a shift register
        gpio_put(SR_SRCLK, 0); sleep_us(BB_SETTLE_USEC);
        gpio_put(SR_SER, sr_get_bit(bit_arr, i)); sleep_us(BB_SETTLE_USEC);
        gpio_put(SR_SRCLK, 1); sleep_us(BB_SETTLE_USEC);
    }

    // Move shift register to output register
    gpio_put(SR_SRCLK, 0); sleep_us(BB_SETTLE_USEC);
    gpio_put(SR_RCLK, 1); sleep_us(BB_SETTLE_USEC);
    gpio_put(SR_RCLK, 0); sleep_us(BB_SETTLE_USEC);

    return 0;
}

int sr_source(signal_source_t source)
{
    switch (source)
    {
        case SIGNAL_NONE:
            gpio_put(nDAC_SEL, 1);
            gpio_put(nEXT_SEL, 1);
            break;
        case SIGNAL_EXTERNAL:
            gpio_put(nDAC_SEL, 1);
            gpio_put(nEXT_SEL, 0);
            break;
        case SIGNAL_INTERNAL:
            gpio_put(nEXT_SEL, 1);
            gpio_put(nDAC_SEL, 0);
            break;
        default:
            return -1;
    }

    return 0;
}