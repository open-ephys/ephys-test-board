// Tests for battmon.c and quadrature.c.

#include "test.h"
#include "fakes.h"
#include "mode.h"
#include "battmon.h"
#include "quadrature.h"

// ADC code for a battery voltage: 0.5x divider, 3.0 V reference, 12 bits
static uint16_t adc_for(float volts)
{
    return (uint16_t)lroundf(volts / 2.0f / VCC_VOLTAGE * 4096.0f);
}

static void test_battery_fraction(void)
{
    mode_context_t ctx;
    fake_reset();
    mode_init(&ctx);
    batt_mon_init();

    fake_adc_value = adc_for(4.15f);
    batt_mon_monitor(&ctx);
    CHECK_NEAR(ctx.battery_voltage, 4.15, 0.003);
    CHECK_NEAR(ctx.battery_frac, 1.0, 0.01);

    fake_adc_value = adc_for(3.5f);
    for (int i = 0; i < BATT_MON_AVGS; i++)
        batt_mon_monitor(&ctx);
    CHECK_NEAR(ctx.battery_frac, 0.0, 0.01);

    fake_adc_value = adc_for(3.565f); // 10 %
    for (int i = 0; i < BATT_MON_AVGS; i++)
        batt_mon_monitor(&ctx);
    CHECK_NEAR(ctx.battery_frac, BATT_LOW_FRAC, 0.01);
}

// The voltage is the mean of the last BATT_MON_AVGS readings: one reading
// that differs moves it by 1/BATT_MON_AVGS of the difference, and a lasting
// change takes BATT_MON_AVGS readings to show in full.
static void test_battery_averaging(void)
{
    mode_context_t ctx;
    fake_reset();
    mode_init(&ctx);
    batt_mon_init();

    fake_adc_value = adc_for(3.8f);
    batt_mon_monitor(&ctx);
    CHECK_NEAR(ctx.battery_voltage, 3.8, 0.002);

    fake_adc_value = adc_for(3.5f);
    batt_mon_monitor(&ctx);
    CHECK_NEAR(ctx.battery_voltage, 3.8 - 0.3 / BATT_MON_AVGS, 0.002);

    fake_adc_value = adc_for(3.8f);
    batt_mon_monitor(&ctx);
    CHECK_NEAR(ctx.battery_voltage, 3.8 - 0.3 / BATT_MON_AVGS, 0.002); // The dip is still in the window

    for (int i = 0; i < BATT_MON_AVGS; i++)
        batt_mon_monitor(&ctx);
    CHECK_NEAR(ctx.battery_voltage, 3.8, 0.002);

    fake_adc_value = adc_for(3.6f);
    for (int i = 0; i < BATT_MON_AVGS - 1; i++)
        batt_mon_monitor(&ctx);
    CHECK(ctx.battery_voltage > 3.605);
    batt_mon_monitor(&ctx);
    CHECK_NEAR(ctx.battery_voltage, 3.6, 0.002);
}

// Changes under 1 % of the range are ignored, so the icon does not flicker
static void test_battery_small_changes_ignored(void)
{
    mode_context_t ctx;
    fake_reset();
    mode_init(&ctx);
    batt_mon_init();
    fake_adc_value = adc_for(3.8f);
    batt_mon_monitor(&ctx);
    float frac = ctx.battery_frac;
    fake_adc_value++; // one ADC step, about 1.5 mV, 0.2 %
    CHECK(!batt_mon_monitor(&ctx));
    CHECK_NEAR(ctx.battery_frac, frac, 0.0);
}

// Drive the decoder as the DMA IRQ does: set the raw count, call the handler
static void encoder_to(int32_t raw)
{
    *fake_quad_counter = (uint32_t)raw;
    fake_quad_handler();
}

static void test_encoder_detents_and_hysteresis(void)
{
    fake_reset();
    quad_init(); // Anchors at raw count 0
    CHECK(!quad_pending_turn());

    encoder_to(3);
    CHECK(!quad_pending_turn());
    encoder_to(4);
    CHECK(quad_pending_turn());
    CHECK_EQ_INT(quad_get_delta(), 1);
    quad_acknowledge_turn();

    // Bouncing back by less than a detent registers nothing
    encoder_to(1);
    CHECK(!quad_pending_turn());
    encoder_to(0);
    CHECK(quad_pending_turn());
    CHECK_EQ_INT(quad_get_delta(), -1);
    quad_acknowledge_turn();

    // A fast turn covering two detents in one update
    encoder_to(8);
    CHECK_EQ_INT(quad_get_delta(), 2);
    CHECK_EQ_INT(quad_get_count(), 2);
    quad_acknowledge_turn();
}

const test_case inputs_tests[] = {
    { "battmon: fraction", test_battery_fraction },
    { "battmon: small changes ignored", test_battery_small_changes_ignored },
    { "battmon: averaging", test_battery_averaging },
    { "quadrature: detents and hysteresis", test_encoder_detents_and_hysteresis },
    { NULL, NULL },
};
