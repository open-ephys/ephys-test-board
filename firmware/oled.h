#pragma once

extern "C"
{
#include "mode.h"
}

int oled_init();
void oled_power_off();
void oled_power_on();
int oled_update_map_menu(const mode_context_t *const ctx);
int oled_update_main_menu(const mode_context_t *const ctx, bool blink);