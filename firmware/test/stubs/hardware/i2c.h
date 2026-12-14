// Host stand-in for hardware/i2c.h. fakes.c backs it with an EEPROM image.
#pragma once
#include "pico/stdlib.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct i2c_inst { int unused; } i2c_inst_t;
extern i2c_inst_t fake_i2c1;
#define i2c1 (&fake_i2c1)

uint i2c_init(i2c_inst_t *i2c, uint baudrate);
int i2c_write_timeout_us(i2c_inst_t *i2c, uint8_t addr, const uint8_t *src, size_t len, bool nostop, uint timeout_us);
int i2c_read_timeout_us(i2c_inst_t *i2c, uint8_t addr, uint8_t *dst, size_t len, bool nostop, uint timeout_us);

#ifdef __cplusplus
}
#endif
