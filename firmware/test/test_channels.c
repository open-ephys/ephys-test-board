// Tests for channels.c and sr.c, against a model of the 74HC595 chain and
// the two source-select lines.

#include "test.h"
#include "fakes.h"
#include "mode.h"
#include "sr.h"
#include "channels.h"

static mode_context_t ctx;

static void setup(void)
{
    fake_reset();
    memset(&ctx, 0, sizeof(ctx));
    mode_init(&ctx);
    channels_init();
}

static void test_init_disconnects_everything(void)
{
    setup();
    CHECK_EQ_INT(fake_sr_num_connected(), 0);
    CHECK(fake_gpio_pad(nDAC_SEL));
    CHECK(fake_gpio_pad(nEXT_SEL));
}

static void test_single_channel(void)
{
    const int channels[] = { 0, 1, 31, 32, 63, 64, 100, 127 };
    setup();
    ctx.test_dest = DEST_SINGLE_CHANNEL;
    for (size_t i = 0; i < sizeof(channels) / sizeof(channels[0]); i++)
    {
        ctx.channel_idx = (uint8_t)channels[i];
        CHECK_EQ_INT(channels_update(&ctx), 0);
        CHECK_EQ_INT(fake_sr_num_connected(), 1);
        CHECK(fake_sr_channel_connected(channels[i]));
    }
}

static void test_single_channel_follows_map(void)
{
    setup();
    for (int i = 0; i < MAX_NUM_CHANNELS; i++)
        ctx.channel_map.channel_map[i] = (uint8_t)(MAX_NUM_CHANNELS - 1 - i);
    ctx.test_dest = DEST_SINGLE_CHANNEL;
    ctx.channel_idx = 5;
    channels_update(&ctx);
    CHECK_EQ_INT(fake_sr_num_connected(), 1);
    CHECK(fake_sr_channel_connected(122));
}

static void test_all_and_none(void)
{
    setup();
    ctx.test_dest = DEST_ALL_CHANNEL;
    channels_update(&ctx);
    CHECK_EQ_INT(fake_sr_num_connected(), MAX_NUM_CHANNELS);

    ctx.channel_map.num_channels = 32;
    channels_update(&ctx);
    CHECK_EQ_INT(fake_sr_num_connected(), 32);

    ctx.test_dest = DEST_NONE;
    channels_update(&ctx);
    CHECK_EQ_INT(fake_sr_num_connected(), 0);
}

static void test_manual(void)
{
    const uint8_t chans[] = { 3, 77, 126 };
    setup();
    CHECK_EQ_INT(channels_update_manual(chans, 3), 0);
    CHECK_EQ_INT(fake_sr_num_connected(), 3);
    CHECK(fake_sr_channel_connected(3));
    CHECK(fake_sr_channel_connected(77));
    CHECK(fake_sr_channel_connected(126));
}

static void test_out_of_range_channel_rejected(void)
{
    const uint8_t chans[] = { 3, 200 };
    setup();
    CHECK(channels_update_manual(chans, 2) != 0);
}

static void test_source_select(void)
{
    setup();
    fake_clear_history();
    sr_source(SIGNAL_INTERNAL);
    CHECK(!fake_gpio_pad(nDAC_SEL));
    CHECK(fake_gpio_pad(nEXT_SEL));
    sr_source(SIGNAL_EXTERNAL);
    CHECK(fake_gpio_pad(nDAC_SEL));
    CHECK(!fake_gpio_pad(nEXT_SEL));
    sr_source(SIGNAL_NONE);
    CHECK(fake_gpio_pad(nDAC_SEL));
    CHECK(fake_gpio_pad(nEXT_SEL));
    CHECK(!fake_sources_both_low_seen());
}

// Initialization should never connect both sources to the bus at once, or
// connect channels the user did not ask for. The fake models the RP2040's
// default pad pull-downs and no external pull resistors; the state before the
// firmware drives the selects is not counted (see check_sources in fakes.c).
static void test_init_has_no_transient_connections(void)
{
    fake_reset();
    channels_init();
    CHECK(!fake_sources_both_low_seen());
    CHECK_EQ_INT(fake_sr_max_connected_seen(), 0);
}

static void test_bit_array_helpers(void)
{
    sr_bit_arr_t a;
    sr_clear(&a);
    CHECK_EQ_INT(sr_set_bit(&a, 0), 0);
    CHECK_EQ_INT(sr_set_bit(&a, 127), 0);
    CHECK_EQ_INT(sr_set_bit(&a, 128), -1);
    CHECK_EQ_INT(sr_set_bit(&a, -1), -1);
    CHECK_EQ_INT(sr_get_bit(&a, 0), 1);
    CHECK_EQ_INT(sr_get_bit(&a, 127), 1);
    CHECK_EQ_INT(sr_get_bit(&a, 64), 0);
    CHECK_EQ_INT(sr_clear_bit(&a, 127), 0);
    CHECK_EQ_INT(sr_get_bit(&a, 127), 0);
}

const test_case channels_tests[] = {
    { "channels: init disconnects everything", test_init_disconnects_everything },
    { "channels: single channel", test_single_channel },
    { "channels: single channel follows map", test_single_channel_follows_map },
    { "channels: all and none", test_all_and_none },
    { "channels: manual list", test_manual },
    { "channels: out-of-range channel rejected", test_out_of_range_channel_rejected },
    { "channels: source select", test_source_select },
    { "channels: init has no transient connections", test_init_has_no_transient_connections },
    { "channels: bit array helpers", test_bit_array_helpers },
    { NULL, NULL },
};
