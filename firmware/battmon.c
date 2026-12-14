#include "battmon.h"
#include "hardware/adc.h"
#include "pico/stdlib.h"
#include "ephys-tester.h"
#include <math.h>

#define BATT_VOLTAGE_LOW 3.5f // Low voltage of linear discharge range
#define BATT_VOLTAGE_HIGH 4.15f // High voltage of linear discharge range

// Last BATT_MON_AVGS readings, one per batt_mon_monitor() call
static uint16_t batt_samples[BATT_MON_AVGS];
static uint32_t batt_sample_sum;
static int batt_sample_idx;
static bool batt_samples_valid;

// Returns the mean battery voltage over the last BATT_MON_AVGS calls. The
// first call fills the whole window with its reading, so the value is usable
// at once.
static float batt_mon_read_voltage()
{
    uint16_t sample = adc_read();

    if (!batt_samples_valid)
    {
        for (int i = 0; i < BATT_MON_AVGS; i++)
            batt_samples[i] = sample;
        batt_sample_sum = (uint32_t)sample * BATT_MON_AVGS;
        batt_sample_idx = 0;
        batt_samples_valid = true;
    }
    else
    {
        batt_sample_sum += sample;
        batt_sample_sum -= batt_samples[batt_sample_idx];
        batt_samples[batt_sample_idx] = sample;
        batt_sample_idx = (batt_sample_idx + 1) % BATT_MON_AVGS;
    }

    const float conversion_factor = VCC_VOLTAGE / (1 << 12);
    return 2.0f * batt_sample_sum / BATT_MON_AVGS * conversion_factor; // Account for the 0.5x voltage divider, and scale to volts
}

int batt_mon_init()
{
    batt_samples_valid = false;

    gpio_init(BATT_MON_EN);
    gpio_set_dir(BATT_MON_EN, GPIO_OUT);
    gpio_put(BATT_MON_EN, 1);

    adc_init();
    adc_gpio_init(BATT_MON_PIN);
    adc_select_input(BATT_MON_ADC);
    adc_set_temp_sensor_enabled(false); // Disable temperature sensor to save power

    gpio_init(VBUS_DETECT);
    gpio_set_dir(VBUS_DETECT, GPIO_IN);

    return 0;
}

bool batt_mon_monitor(mode_context_t *ctx)
{
    ctx->battery_voltage = batt_mon_read_voltage();
    float batt_frac = (ctx->battery_voltage - BATT_VOLTAGE_LOW) / (BATT_VOLTAGE_HIGH - BATT_VOLTAGE_LOW);

    bool ctx_changed = false;
    if (fabsf(ctx->battery_frac - batt_frac) > 0.01f) {
        ctx->battery_frac = batt_frac;
        ctx_changed = true;
    }

    bool usb_detected = gpio_get(VBUS_DETECT);
    if (ctx->usb_detected != usb_detected) {
        ctx->usb_detected = usb_detected;
        ctx_changed = true;
    }

    return ctx_changed;
}
