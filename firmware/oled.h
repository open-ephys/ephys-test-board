#pragma once

extern "C"
{
#include "mode.h"
}

// Shows the splash screen: the firmware version at the top left and, unless
// board_rev is empty, the board revision at the top right
int oled_init(const char *version, const char *board_rev);
void oled_power_off();
void oled_power_on();
int oled_update_map_menu(const mode_context_t *const ctx);
int oled_update_main_menu(const mode_context_t *const ctx, bool blink);