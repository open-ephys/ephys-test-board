// Tests for eeprom.c against a fake module EEPROM.

#include "test.h"
#include "fakes.h"
#include "mode.h"
#include "eeprom.h"

static mode_context_t ctx;

#define MAP_ADDR(n) (0x0400 + (n) * 0x0400)

static void write_str(uint16_t addr, const char *s, size_t field)
{
    memset(&fake_eeprom[addr], 0, field);
    memcpy(&fake_eeprom[addr], s, strlen(s) < field ? strlen(s) : field);
}

static void write_map(int n, const char *name, int num_chan, int first_value, int stride)
{
    fake_eeprom[MAP_ADDR(n)] = (uint8_t)num_chan;
    write_str(MAP_ADDR(n) + 1, name, EEPROM_MAP_NAME_SIZE);
    for (int i = 0; i < num_chan; i++)
        fake_eeprom[MAP_ADDR(n) + 0x21 + i] = (uint8_t)((first_value + i * stride) % 256);
}

// A valid image with two maps: map 0 is 64 channels 0..63, map 1 is 32
// channels counting down from 127.
static void setup(void)
{
    fake_reset();
    memset(&ctx, 0, sizeof(ctx));
    mode_init(&ctx);
    eeprom_init();

    fake_module_present = true;
    memcpy(fake_eeprom, "open-ephys", 10);
    fake_eeprom[0x0A] = 1;
    fake_eeprom[0x0B] = 0;
    write_str(0x0C, "Test module", EEPROM_MODULE_NAME_SIZE);
    fake_eeprom[0x2C] = 'B';
    fake_eeprom[0x2D] = 2;
    write_map(0, "Map zero", 64, 0, 1);
    write_map(1, "Map one", 32, 127, -1 + 256);
}

static bool is_default(void)
{
    if (strcmp(ctx.module.name, "Default-128") != 0) return false;
    if (ctx.channel_map.num_channels != MAX_NUM_CHANNELS) return false;
    for (int i = 0; i < MAX_NUM_CHANNELS; i++)
        if (ctx.channel_map.channel_map[i] != i) return false;
    return true;
}

static void test_valid_image(void)
{
    setup();
    CHECK_EQ_INT(eeprom_read_module(&ctx, 0), 2);
    CHECK_EQ_STR(ctx.module.name, "Test module");
    CHECK_EQ_INT(ctx.module.pcb_rev, 'B');
    CHECK_EQ_STR(ctx.channel_map.name, "Map zero");
    CHECK_EQ_INT(ctx.channel_map.index, 0);
    CHECK_EQ_INT(ctx.channel_map.num_channels, 64);
    CHECK_EQ_INT(ctx.channel_map.channel_map[0], 0);
    CHECK_EQ_INT(ctx.channel_map.channel_map[63], 63);

    CHECK_EQ_INT(eeprom_read_module(&ctx, 1), 2);
    CHECK_EQ_STR(ctx.channel_map.name, "Map one");
    CHECK_EQ_INT(ctx.channel_map.index, 1);
    CHECK_EQ_INT(ctx.channel_map.num_channels, 32);
    CHECK_EQ_INT(ctx.channel_map.channel_map[0], 127);
    CHECK_EQ_INT(ctx.channel_map.channel_map[31], 96);
}

static void test_falls_back_to_default(void)
{
    setup();
    fake_module_present = false;
    CHECK_EQ_INT(eeprom_read_module(&ctx, 0), -1);
    CHECK(is_default());

    setup();
    fake_eeprom[0] = 'O';
    CHECK_EQ_INT(eeprom_read_module(&ctx, 0), -1);
    CHECK(is_default());

    setup();
    fake_eeprom[0x0A] = 2;
    CHECK_EQ_INT(eeprom_read_module(&ctx, 0), -1);
    CHECK(is_default());

    setup();
    fake_eeprom[0x2D] = 0;
    CHECK_EQ_INT(eeprom_read_module(&ctx, 0), -1);
    CHECK(is_default());

    setup();
    CHECK_EQ_INT(eeprom_read_module(&ctx, 2), -1); // Only maps 0 and 1 exist
    CHECK(is_default());

    setup();
    CHECK_EQ_INT(eeprom_read_module(&ctx, -1), -1); // User chose the default map
    CHECK(is_default());

    setup();
    fake_eeprom[MAP_ADDR(0)] = MAX_NUM_CHANNELS + 1;
    CHECK_EQ_INT(eeprom_read_module(&ctx, 0), -1);
    CHECK(is_default());

    setup();
    fake_i2c_fail = true;
    CHECK_EQ_INT(eeprom_read_module(&ctx, 0), -1);
    CHECK(is_default());
}

// A map with no channels leaves nothing to route and makes channel_idx
// wrap to 255, past the end of channel_map[].
static void test_rejects_empty_map(void)
{
    setup();
    fake_eeprom[MAP_ADDR(0)] = 0;
    CHECK_EQ_INT(eeprom_read_module(&ctx, 0), -1);
    CHECK(is_default());
}

// A map entry above 127 makes channels_update() fail, so the switches are
// never set.
static void test_rejects_out_of_range_entry(void)
{
    setup();
    fake_eeprom[MAP_ADDR(0) + 0x21 + 10] = 200;
    CHECK_EQ_INT(eeprom_read_module(&ctx, 0), -1);
    CHECK(is_default());
}

// Names that fill their whole field have no terminator in the EEPROM. The
// strings in ctx must still be terminated, because the display prints them
// with print(const char *).
static void test_long_names_terminated(void)
{
    setup();
    memset(&fake_eeprom[0x0C], 'M', EEPROM_MODULE_NAME_SIZE);
    memset(&fake_eeprom[MAP_ADDR(0) + 1], 'N', EEPROM_MAP_NAME_SIZE);
    memset(&ctx.module, 'x', sizeof(ctx.module));
    eeprom_read_module(&ctx, 0);
    CHECK(memchr(ctx.module.name, '\0', sizeof(ctx.module.name)) != NULL);
    CHECK(memchr(ctx.channel_map.name, '\0', sizeof(ctx.channel_map.name)) != NULL);
}

// Map 63 would start at 0x10000, past the 16-bit address space, so only maps
// 0 to 62 are offered.
static void test_map_count_limited_to_address_space(void)
{
    setup();
    fake_eeprom[0x2D] = 200;
    CHECK_EQ_INT(eeprom_read_module(&ctx, 0), 63);
    CHECK_EQ_INT(eeprom_read_module(&ctx, 63), -1);
    CHECK(is_default());
}

const test_case eeprom_tests[] = {
    { "eeprom: valid image", test_valid_image },
    { "eeprom: falls back to default", test_falls_back_to_default },
    { "eeprom: rejects empty map", test_rejects_empty_map },
    { "eeprom: rejects out-of-range map entry", test_rejects_out_of_range_entry },
    { "eeprom: long names terminated", test_long_names_terminated },
    { "eeprom: map count limited to address space", test_map_count_limited_to_address_space },
    { NULL, NULL },
};
