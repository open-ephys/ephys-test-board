// Host stand-in for the SH1106G display driver, used by render_screens.cpp.
// It keeps the real Adafruit_GFX drawing and font code but draws into a
// framebuffer in memory, and hands each frame to screen_capture() when
// oled.cpp calls display().
#pragma once

#include "Adafruit_GFX.h"

#define SH110X_BLACK 0
#define SH110X_WHITE 1
#define SH110X_INVERSE 2
#define SH110X_DISPLAYOFF 0xAE
#define SH110X_DISPLAYON 0xAF

#ifndef spi1
#define spi1 nullptr
#endif

void screen_capture(const uint8_t *pixels, int width, int height);

class Adafruit_SH1106G : public Adafruit_GFX {
public:
    Adafruit_SH1106G(uint16_t w, uint16_t h, int8_t, int8_t, int8_t, int8_t, int8_t, void *, uint = 0)
        : Adafruit_GFX(w, h) {}

    bool begin(uint8_t = 0x3C, bool = true);
    void display(void) { screen_capture(&pixels[0][0], WIDTH, HEIGHT); }
    void clearDisplay(void);
    void oled_command(uint8_t) {}

    // NB: Drawn in the user's orientation. The firmware's setRotation(2)
    // only compensates for how the panel is mounted.
    void drawPixel(int16_t x, int16_t y, uint16_t color) override
    {
        if (x < 0 || y < 0 || x >= WIDTH || y >= HEIGHT) return;
        uint8_t &p = pixels[y][x];
        p = color == SH110X_WHITE ? 1 : color == SH110X_BLACK ? 0 : !p;
    }

private:
    uint8_t pixels[64][128] = {};
};
