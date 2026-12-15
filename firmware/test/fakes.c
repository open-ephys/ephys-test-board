#include <string.h>

#include "fakes.h"
#include "ephys-tester.h"
#include "hardware/i2c.h"
#include "hardware/adc.h"
#include "hardware/pio.h"
#include "spi.pio.h"
#include "quadrature.pio.h"

// ---------------------------------------------------------------------------
// GPIO and the shift register chain
// ---------------------------------------------------------------------------

static bool gpio_out[FAKE_NUM_GPIO];
static bool gpio_val[FAKE_NUM_GPIO];
static bool gpio_inv[FAKE_NUM_GPIO];

static bool sr_stage[MAX_NUM_CHANNELS];  // Shift stages, [0] nearest SER
static bool sr_output[MAX_NUM_CHANNELS]; // Storage register outputs (pad level)
static int sr_max_connected;
static bool sources_both_low;

bool fake_gpio_pad(uint32_t gpio)
{
    return gpio_out[gpio] ? (gpio_val[gpio] ^ gpio_inv[gpio]) : false;
}

// NB: Before the firmware makes either select an output, both pads read low,
// as the RP2040's default pull-downs hold them. That state comes from the
// hardware, so only count it once the firmware drives one of the pins.
static void check_sources(void)
{
    bool driven = gpio_out[nDAC_SEL] || gpio_out[nEXT_SEL];
    if (driven && !fake_gpio_pad(nDAC_SEL) && !fake_gpio_pad(nEXT_SEL))
        sources_both_low = true;
}

int fake_sr_num_connected(void)
{
    int n = 0;
    for (int i = 0; i < MAX_NUM_CHANNELS; i++)
        n += !sr_output[i];
    return n;
}

static void pad_changed(uint32_t gpio, bool before, bool after)
{
    if (gpio == SR_nSRCLR && !after)
        memset(sr_stage, 0, sizeof(sr_stage));

    if (gpio == SR_SRCLK && !before && after && fake_gpio_pad(SR_nSRCLR))
    {
        memmove(&sr_stage[1], &sr_stage[0], (MAX_NUM_CHANNELS - 1) * sizeof(bool));
        sr_stage[0] = fake_gpio_pad(SR_SER);
    }

    if (gpio == SR_RCLK && !before && after)
    {
        memcpy(sr_output, sr_stage, sizeof(sr_output));
        int n = fake_sr_num_connected();
        if (n > sr_max_connected)
            sr_max_connected = n;
    }

    if (gpio == nDAC_SEL || gpio == nEXT_SEL)
        check_sources();
}

static void set_pin(uint32_t gpio, bool out, bool val, bool inv)
{
    bool before = fake_gpio_pad(gpio);
    gpio_out[gpio] = out;
    gpio_val[gpio] = val;
    gpio_inv[gpio] = inv;
    pad_changed(gpio, before, fake_gpio_pad(gpio));
}

void gpio_init(uint gpio) { set_pin(gpio, false, false, false); }
void gpio_set_dir(uint gpio, bool out) { set_pin(gpio, out, gpio_val[gpio], gpio_inv[gpio]); }
void gpio_put(uint gpio, bool value) { set_pin(gpio, gpio_out[gpio], value, gpio_inv[gpio]); }
void gpio_set_outover(uint gpio, uint value) { set_pin(gpio, gpio_out[gpio], gpio_val[gpio], value == GPIO_OVERRIDE_INVERT); }
void gpio_set_function(uint gpio, uint fn) { (void)gpio; (void)fn; }
void gpio_pull_up(uint gpio) { (void)gpio; }

bool fake_module_present;

bool gpio_get(uint gpio)
{
    if (gpio == MODULE_DETECT)
        return fake_module_present;
    if (gpio == VBUS_DETECT)
        return false;
    return fake_gpio_pad(gpio);
}

bool fake_sr_channel_connected(int ch) { return !sr_output[ch]; }
int fake_sr_max_connected_seen(void) { return sr_max_connected; }
bool fake_sources_both_low_seen(void) { return sources_both_low; }

void fake_clear_history(void)
{
    sr_max_connected = fake_sr_num_connected();
    sources_both_low = false;
    check_sources();
}

void sleep_us(uint64_t us) { (void)us; }
void sleep_ms(uint32_t ms) { (void)ms; }

// ---------------------------------------------------------------------------
// I2C EEPROM (24xx64-style: two address bytes, then sequential reads)
// ---------------------------------------------------------------------------

i2c_inst_t fake_i2c1;
uint8_t fake_eeprom[FAKE_EEPROM_SIZE];
bool fake_i2c_fail;
static uint16_t eeprom_ptr;

uint i2c_init(i2c_inst_t *i2c, uint baudrate) { (void)i2c; return baudrate; }

int i2c_write_timeout_us(i2c_inst_t *i2c, uint8_t addr, const uint8_t *src, size_t len, bool nostop, uint timeout_us)
{
    (void)i2c; (void)addr; (void)nostop; (void)timeout_us;
    if (fake_i2c_fail || !fake_module_present)
        return PICO_ERROR_GENERIC;
    if (len >= 2)
        eeprom_ptr = (uint16_t)((src[0] << 8 | src[1]) % FAKE_EEPROM_SIZE);
    return (int)len;
}

int i2c_read_timeout_us(i2c_inst_t *i2c, uint8_t addr, uint8_t *dst, size_t len, bool nostop, uint timeout_us)
{
    (void)i2c; (void)addr; (void)nostop; (void)timeout_us;
    if (fake_i2c_fail || !fake_module_present)
        return PICO_ERROR_GENERIC;
    for (size_t i = 0; i < len; i++)
    {
        dst[i] = fake_eeprom[eeprom_ptr];
        eeprom_ptr = (eeprom_ptr + 1) % FAKE_EEPROM_SIZE;
    }
    return (int)len;
}

// ---------------------------------------------------------------------------
// ADC
// ---------------------------------------------------------------------------

uint16_t fake_adc_value;

void adc_init(void) {}
void adc_gpio_init(uint gpio) { (void)gpio; }
void adc_select_input(uint input) { (void)input; }
void adc_set_temp_sensor_enabled(bool enable) { (void)enable; }
uint16_t adc_read(void) { return fake_adc_value; }

// ---------------------------------------------------------------------------
// PIO, DMA
// ---------------------------------------------------------------------------

pio_hw_t fake_pio0, fake_pio1;
const pio_program_t spi_cpha1_cs_program;
const pio_program_t quadrature_decoder_program;
volatile uint32_t *fake_quad_counter;
void (*fake_quad_handler)(void);

uint pio_add_program(PIO pio, const pio_program_t *program) { (void)pio; (void)program; return 0; }
bool pio_sm_is_tx_fifo_full(PIO pio, uint sm) { (void)pio; (void)sm; return false; }
bool pio_sm_is_rx_fifo_empty(PIO pio, uint sm) { (void)pio; (void)sm; return false; }

void pio_spi_cs_init(PIO pio, uint sm, uint prog_offs, uint n_bits, float clkdiv,
                     bool cpha, bool cpol, uint pin_cs, uint pin_mosi, uint pin_miso)
{
    (void)pio; (void)sm; (void)prog_offs; (void)n_bits; (void)clkdiv;
    (void)cpha; (void)cpol; (void)pin_cs; (void)pin_mosi; (void)pin_miso;
}

void pio_quadrature_init(PIO pio, uint sm, uint enc_a, int *dma_chan,
                         volatile uint32_t *counter, irq_handler_t dma_handler)
{
    (void)pio; (void)sm; (void)enc_a;
    *dma_chan = 0;
    fake_quad_counter = counter;
    fake_quad_handler = dma_handler;
}

void dma_channel_acknowledge_irq0(uint channel) { (void)channel; }
void dma_channel_start(uint channel) { (void)channel; }

// ---------------------------------------------------------------------------

void fake_reset(void)
{
    memset(gpio_out, 0, sizeof(gpio_out));
    memset(gpio_val, 0, sizeof(gpio_val));
    memset(gpio_inv, 0, sizeof(gpio_inv));
    // The 74HC595 powers up with unknown contents; start with all outputs
    // high (disconnected) so tests see only what the firmware does.
    for (int i = 0; i < MAX_NUM_CHANNELS; i++)
        sr_stage[i] = sr_output[i] = true;
    sr_max_connected = 0;
    sources_both_low = false;
    memset(fake_eeprom, 0xFF, sizeof(fake_eeprom));
    fake_module_present = false;
    fake_i2c_fail = false;
    eeprom_ptr = 0;
    fake_adc_value = 0;
    memset(&fake_pio0, 0, sizeof(fake_pio0));
    memset(&fake_pio1, 0, sizeof(fake_pio1));
}
