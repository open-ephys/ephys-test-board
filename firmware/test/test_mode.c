// Tests for mode.c: the menu state machine and the strings it shows.

#include "test.h"
#include "mode.h"

#include "lut.h"

static mode_context_t ctx;

static void setup(void)
{
    memset(&ctx, 0, sizeof(ctx));
    mode_init(&ctx);
}

static void turn(int delta, int times)
{
    for (int i = 0; i < times; i++)
        mode_update_from_knob(&ctx, delta);
}

static void test_init_defaults(void)
{
    setup();
    CHECK_EQ_INT(ctx.selection, SELECTION_DEST);
    CHECK_EQ_INT(ctx.test_dest, DEST_ALL_CHANNEL);
    CHECK_EQ_INT(ctx.signal.waveform, WAVEFORM_SINE);
    CHECK_EQ_INT(ctx.signal.amp_rshift, 4);
    CHECK_EQ_INT(ctx.signal.freq_lut_idx, DEFAULT_FREQ_INDEX);
    CHECK_NEAR(ctx.signal.offset_uV, 0.0, 0.0);
    CHECK_EQ_INT(ctx.channel_map.num_channels, MAX_NUM_CHANNELS);
    for (int i = 0; i < MAX_NUM_CHANNELS; i++)
        CHECK_EQ_INT(ctx.channel_map.channel_map[i], i);
    CHECK_EQ_STR(mode_str(&ctx, SELECTION_AMPLITUDE), "312.5 uV");
    CHECK_EQ_STR(mode_str(&ctx, SELECTION_FREQHZ), "1000.0");
}

static void test_destination_clamps(void)
{
    setup();
    ctx.selection = SELECTION_DEST;
    CHECK_EQ_INT(mode_update_from_knob(&ctx, -1), MODE_UPDATE_INPUTSOURCE);
    turn(-1, 10);
    CHECK_EQ_INT(ctx.test_dest, DEST_NONE);
    turn(+1, 10);
    CHECK_EQ_INT(ctx.test_dest, DEST_CYCLE_CHANNEL_FAST);
}

static void test_waveform_clamps_and_scale_flag(void)
{
    setup();
    ctx.selection = SELECTION_WAVEFORM;
    CHECK_EQ_INT(mode_update_from_knob(&ctx, -1), MODE_UPDATE_SIGNAL);
    turn(-1, 10);
    CHECK_EQ_INT(ctx.signal.waveform, WAVEFORM_GND);
    CHECK(!ctx.signal.use_scale);

    const bool expect_scale[WAVEFORM_NUM_WAVEFORMS] = {
        [WAVEFORM_GND] = false, [WAVEFORM_DC] = false, [WAVEFORM_SINE] = false,
        [WAVEFORM_SAW] = false, [WAVEFORM_SPIKESLF] = true,
        [WAVEFORM_SPIKESMF] = true, [WAVEFORM_SPIKESHF] = true,
        [WAVEFORM_EXTERNAL] = true,
    };
    for (int w = WAVEFORM_GND + 1; w < WAVEFORM_NUM_WAVEFORMS; w++)
    {
        turn(+1, 1);
        CHECK_EQ_INT(ctx.signal.waveform, w);
        CHECK_EQ_INT(ctx.signal.use_scale, expect_scale[w]);
    }
    turn(+1, 5);
    CHECK_EQ_INT(ctx.signal.waveform, WAVEFORM_EXTERNAL);
}

// The amplitude list in the manual. 156.25 and 78.125 are exact ties, which
// printf rounds to even.
static void test_amplitude_steps_and_strings(void)
{
    static const char *expected[DAC_MAX_SHIFT + 1] = {
        "5000 uV", "2500 uV", "1250 uV", "625 uV", "312.5 uV", "156.2 uV",
        "78.12 uV", "39.06 uV", "19.53 uV", "9.766 uV", "4.883 uV",
    };
    setup();
    ctx.selection = SELECTION_AMPLITUDE;
    turn(+1, 20);
    CHECK_EQ_INT(ctx.signal.amp_rshift, 0);
    for (int rs = 0; rs <= DAC_MAX_SHIFT; rs++)
    {
        CHECK_EQ_INT(ctx.signal.amp_rshift, rs);
        CHECK_EQ_STR(mode_str(&ctx, SELECTION_AMPLITUDE), expected[rs]);
        turn(-1, 1);
    }
    turn(-1, 5);
    CHECK_EQ_INT(ctx.signal.amp_rshift, DAC_MAX_SHIFT);
}

// Spike gain: 10 % to 2000 % in 10 % steps
static void test_spike_gain_limits(void)
{
    setup();
    ctx.signal.waveform = WAVEFORM_SPIKESMF;
    ctx.signal.use_scale = true;
    ctx.selection = SELECTION_AMPLITUDE;

    turn(+1, 300);
    CHECK_EQ_STR(mode_str(&ctx, SELECTION_AMPLITUDE), "2000 %");
    CHECK(ctx.signal.amp_scale <= SIG_MAX_AMP_SCALE + 1e-3f);

    turn(-1, 300);
    CHECK_EQ_STR(mode_str(&ctx, SELECTION_AMPLITUDE), "10 %");
    CHECK(ctx.signal.amp_scale >= 0.1f - 1e-3f);

    // Back up to 100 % from the bottom: 9 steps of 10 %
    turn(+1, 9);
    CHECK_EQ_STR(mode_str(&ctx, SELECTION_AMPLITUDE), "100 %");
}

static void test_offset_limits_and_strings(void)
{
    setup();
    ctx.signal.waveform = WAVEFORM_DC;
    ctx.selection = SELECTION_OFFSET;
    turn(+1, 600);
    CHECK_NEAR(ctx.signal.offset_uV, MAX_AMPLITUDE_UV, 0.0);
    CHECK_EQ_STR(mode_str(&ctx, SELECTION_OFFSET), "5000.0 uV");
    turn(-1, 1200);
    CHECK_NEAR(ctx.signal.offset_uV, -MAX_AMPLITUDE_UV, 0.0);
    CHECK_EQ_STR(mode_str(&ctx, SELECTION_OFFSET), "-5000.0 uV");
    turn(+1, 499);
    CHECK_EQ_STR(mode_str(&ctx, SELECTION_OFFSET), "-10.0 uV");
}

// The frequency list in the manual
static void test_frequency_steps_and_strings(void)
{
    static const char *expected[NUM_FREQS] = {
        "  0.1", "  0.5", "  1.0", "  5.0", " 10.0", " 50.0", "100.0",
        "500.0", "1000.0", "5000.0", "10000.0",
    };
    setup();
    ctx.selection = SELECTION_FREQHZ;
    turn(-1, 20);
    CHECK_EQ_INT(ctx.signal.freq_lut_idx, 0);
    for (int i = 0; i < NUM_FREQS; i++)
    {
        CHECK_EQ_INT(ctx.signal.freq_lut_idx, i);
        CHECK_EQ_STR(mode_str(&ctx, SELECTION_FREQHZ), expected[i]);
        turn(+1, 1);
    }
    CHECK_EQ_INT(ctx.signal.freq_lut_idx, NUM_FREQS - 1);
}

// Each table row must give its frequency: f = 1e6 * step / (us * 2500)
static void test_freq_lut_consistent(void)
{
    for (int i = 0; i < NUM_FREQS; i++)
    {
        double f = (double)FREQ_LUT[i][0] / FREQ_LUT[i][1];
        double f_gen = 1e6 * FREQ_LUT[i][3] / ((double)FREQ_LUT[i][2] * SINE_LUT_LENGTH);
        CHECK_NEAR(f_gen, f, f * 1e-9);
        CHECK(SINE_LUT_LENGTH % FREQ_LUT[i][3] == 0); // whole number of points per period
    }
}

static void test_channel_wraps_only_in_single_mode(void)
{
    setup();
    ctx.test_dest = DEST_SINGLE_CHANNEL;
    ctx.channel_map.num_channels = 64;
    ctx.selection = SELECTION_CHANNEL;
    CHECK_EQ_INT(mode_update_from_knob(&ctx, -1), MODE_UPDATE_CHANNEL);
    CHECK_EQ_INT(ctx.channel_idx, 63);
    CHECK_EQ_STR(mode_str(&ctx, SELECTION_CHANNEL), "63");
    turn(+1, 1);
    CHECK_EQ_INT(ctx.channel_idx, 0);

    ctx.test_dest = DEST_ALL_CHANNEL;
    turn(+1, 5);
    CHECK_EQ_INT(ctx.channel_idx, 0);
    CHECK_EQ_STR(mode_str(&ctx, SELECTION_CHANNEL), "All");
    ctx.test_dest = DEST_NONE;
    CHECK_EQ_STR(mode_str(&ctx, SELECTION_CHANNEL), "~");
}

static void test_cycle_increment_wraps(void)
{
    setup();
    ctx.test_dest = DEST_CYCLE_CHANNEL_FAST;
    ctx.channel_map.num_channels = 3;
    ctx.channel_idx = 2;
    mode_increment_channel(&ctx);
    CHECK_EQ_INT(ctx.channel_idx, 0);
    mode_increment_channel(&ctx);
    CHECK_EQ_INT(ctx.channel_idx, 1);
}

// Walk the highlight once around the menu and compare with the expected order
static void check_menu_order(mode_dest_t dest, mode_waveform_t wf, const mode_selection_t *order, int n)
{
    setup();
    ctx.test_dest = dest;
    ctx.signal.waveform = wf;
    for (int i = 0; i < n; i++)
    {
        CHECK_EQ_INT(ctx.selection, order[i]);
        mode_cycle_selection(&ctx);
    }
    CHECK_EQ_INT(ctx.selection, SELECTION_DEST);
}

static void test_menu_order(void)
{
    const mode_selection_t sine[] = { SELECTION_DEST, SELECTION_WAVEFORM, SELECTION_OFFSET, SELECTION_AMPLITUDE, SELECTION_FREQHZ };
    const mode_selection_t sine_single[] = { SELECTION_DEST, SELECTION_CHANNEL, SELECTION_WAVEFORM, SELECTION_OFFSET, SELECTION_AMPLITUDE, SELECTION_FREQHZ };
    const mode_selection_t dc[] = { SELECTION_DEST, SELECTION_WAVEFORM, SELECTION_OFFSET };
    const mode_selection_t gnd[] = { SELECTION_DEST, SELECTION_WAVEFORM };
    const mode_selection_t spikes[] = { SELECTION_DEST, SELECTION_WAVEFORM, SELECTION_OFFSET, SELECTION_AMPLITUDE };

    check_menu_order(DEST_ALL_CHANNEL, WAVEFORM_SINE, sine, 5);
    check_menu_order(DEST_ALL_CHANNEL, WAVEFORM_SAW, sine, 5);
    check_menu_order(DEST_SINGLE_CHANNEL, WAVEFORM_SINE, sine_single, 6);
    check_menu_order(DEST_CYCLE_CHANNEL_SLOW, WAVEFORM_SINE, sine, 5);
    check_menu_order(DEST_ALL_CHANNEL, WAVEFORM_DC, dc, 3);
    check_menu_order(DEST_ALL_CHANNEL, WAVEFORM_GND, gnd, 2);
    check_menu_order(DEST_ALL_CHANNEL, WAVEFORM_EXTERNAL, gnd, 2);
    check_menu_order(DEST_ALL_CHANNEL, WAVEFORM_SPIKESLF, spikes, 4);
}

static void test_titles_match_waveform(void)
{
    setup();
    ctx.signal.waveform = WAVEFORM_SINE;
    CHECK_EQ_STR(title_str(&ctx, SELECTION_AMPLITUDE), "Amp.:");
    CHECK_EQ_STR(title_str(&ctx, SELECTION_FREQHZ), "Freq. (Hz):");
    ctx.signal.waveform = WAVEFORM_SPIKESHF;
    CHECK_EQ_STR(title_str(&ctx, SELECTION_AMPLITUDE), "Gain.:");
    CHECK_EQ_STR(title_str(&ctx, SELECTION_FREQHZ), "Fs:");
    CHECK_EQ_STR(mode_str(&ctx, SELECTION_FREQHZ), "30 kHz");
    ctx.signal.waveform = WAVEFORM_GND;
    CHECK_EQ_STR(title_str(&ctx, SELECTION_OFFSET), "");
    CHECK_EQ_STR(title_str(&ctx, SELECTION_AMPLITUDE), "");
    CHECK_EQ_STR(mode_str(&ctx, SELECTION_WAVEFORM), "Ground");
    ctx.signal.waveform = WAVEFORM_DC;
    CHECK_EQ_STR(title_str(&ctx, SELECTION_OFFSET), "Offset:");
    CHECK_EQ_STR(title_str(&ctx, SELECTION_FREQHZ), "");
}

const test_case mode_tests[] = {
    { "mode: init defaults", test_init_defaults },
    { "mode: destination clamps", test_destination_clamps },
    { "mode: waveform clamps and scale flag", test_waveform_clamps_and_scale_flag },
    { "mode: amplitude steps and strings", test_amplitude_steps_and_strings },
    { "mode: spike gain limits", test_spike_gain_limits },
    { "mode: offset limits and strings", test_offset_limits_and_strings },
    { "mode: frequency steps and strings", test_frequency_steps_and_strings },
    { "mode: frequency table consistent", test_freq_lut_consistent },
    { "mode: channel wraps only in single mode", test_channel_wraps_only_in_single_mode },
    { "mode: cycle increment wraps", test_cycle_increment_wraps },
    { "mode: menu order", test_menu_order },
    { "mode: titles match waveform", test_titles_match_waveform },
    { NULL, NULL },
};
