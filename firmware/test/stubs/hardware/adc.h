#pragma once
#include "pico/stdlib.h"

#ifdef __cplusplus
extern "C" {
#endif

void adc_init(void);
void adc_gpio_init(uint gpio);
void adc_select_input(uint input);
void adc_set_temp_sensor_enabled(bool enable);
uint16_t adc_read(void);

#ifdef __cplusplus
}
#endif
