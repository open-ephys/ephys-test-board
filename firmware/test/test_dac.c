// Tests for ad5683.c: the SPI frame and the amplitude/offset arithmetic.

#include "test.h"
#include "fakes.h"
#include "ad5683.h"

static pio_spi_inst_t spi;

static void setup(void)
{
    fake_reset();
    spi.pio = pio0;
    spi.sm = 0;
    ad5683_init(&spi);
}

// Code most recently sent to the DAC, from the 24-bit frame in bits 31..8
static uint32_t last_frame(void) { return fake_pio0.txf[0]; }
static uint16_t last_code(void) { return (uint16_t)(last_frame() >> 12); }

static void test_frame_format(void)
{
    setup();
    ad5683_write_dac(&spi, 0xABCD);
    CHECK_EQ_INT(last_frame() >> 28, 0x3);           // Write DAC and input register
    CHECK_EQ_INT((last_frame() >> 12) & 0xFFFF, 0xABCD);
    CHECK_EQ_INT(last_frame() & 0xFFF, 0);           // Unused low bits
}

static void test_rs_full_scale_and_midscale(void)
{
    setup();
    CHECK_EQ_INT(ad5683_write_dac_rs(&spi, DAC_MIDSCALE, 0, DAC_MIDSCALE), CLIP_NONE);
    CHECK_EQ_INT(last_code(), DAC_MIDSCALE);
    CHECK_EQ_INT(ad5683_write_dac_rs(&spi, DAC_FULLSCALE, 0, DAC_MIDSCALE), CLIP_NONE);
    CHECK_EQ_INT(last_code(), DAC_FULLSCALE);
    CHECK_EQ_INT(ad5683_write_dac_rs(&spi, 0, 0, DAC_MIDSCALE), CLIP_NONE);
    CHECK_EQ_INT(last_code(), 0);
}

static void test_rs_attenuation(void)
{
    setup();
    // 4.883 uV setting: a full-scale table swings +/-32 codes
    ad5683_write_dac_rs(&spi, DAC_FULLSCALE, DAC_MAX_SHIFT, DAC_MIDSCALE);
    CHECK_EQ_INT(last_code(), DAC_MIDSCALE + 32);
    ad5683_write_dac_rs(&spi, 0, DAC_MAX_SHIFT, DAC_MIDSCALE);
    CHECK_EQ_INT(last_code(), DAC_MIDSCALE - 32);
}

static void test_rs_clipping(void)
{
    setup();
    CHECK_EQ_INT(ad5683_write_dac_rs(&spi, DAC_FULLSCALE, 0, DAC_MIDSCALE + 10), CLIP_HIGH);
    CHECK_EQ_INT(last_code(), DAC_FULLSCALE);
    CHECK_EQ_INT(ad5683_write_dac_rs(&spi, 0, 0, DAC_MIDSCALE - 10), CLIP_LOW);
    CHECK_EQ_INT(last_code(), 0);
}

static void test_scale(void)
{
    setup();
    CHECK_EQ_INT(ad5683_write_dac_scale(&spi, DAC_MIDSCALE + 1000, 2.0f, DAC_MIDSCALE), CLIP_NONE);
    CHECK_EQ_INT(last_code(), DAC_MIDSCALE + 2000);
    CHECK_EQ_INT(ad5683_write_dac_scale(&spi, DAC_MIDSCALE - 1000, 0.5f, DAC_MIDSCALE), CLIP_NONE);
    CHECK_EQ_INT(last_code(), DAC_MIDSCALE - 500);
    CHECK_EQ_INT(ad5683_write_dac_scale(&spi, DAC_FULLSCALE, 20.0f, DAC_MIDSCALE), CLIP_HIGH);
    CHECK_EQ_INT(last_code(), DAC_FULLSCALE);
    CHECK_EQ_INT(ad5683_write_dac_scale(&spi, 0, 20.0f, DAC_MIDSCALE), CLIP_LOW);
    CHECK_EQ_INT(last_code(), 0);
}

const test_case dac_tests[] = {
    { "dac: frame format", test_frame_format },
    { "dac: right shift, full scale and midscale", test_rs_full_scale_and_midscale },
    { "dac: right shift attenuation", test_rs_attenuation },
    { "dac: right shift clipping", test_rs_clipping },
    { "dac: scale and clipping", test_scale },
    { NULL, NULL },
};
