// Renders the screens the firmware draws, for the user manual. Runs the real
// oled.cpp and mode.c on the host; only the panel driver is replaced (see
// stubs/Adafruit_SH110X.h). Each screen is written as a plain PBM image.
//
//   render_screens OUTPUT_DIR

#include <cstdio>
#include <cstring>
#include <string>

#include "Adafruit_SH110X.h"
#include "oled.h"
#include "oe-splash.h"

extern "C" {
#include "mode.h"
#include "eeprom.h"
}

static std::string out_dir = ".";
static std::string next_name;

void screen_capture(const uint8_t *pixels, int width, int height)
{
    if (next_name.empty()) return;
    std::string path = out_dir + "/" + next_name + ".pbm";
    FILE *f = std::fopen(path.c_str(), "w");
    if (!f) { std::perror(path.c_str()); return; }
    std::fprintf(f, "P1\n%d %d\n", width, height);
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
            std::fputc(pixels[y * width + x] ? '1' : '0', f);
        std::fputc('\n', f);
    }
    std::fclose(f);
    std::printf("wrote %s\n", path.c_str());
    next_name.clear();
}

// Same as the real driver's begin(): clear, then draw the splash bitmap
bool Adafruit_SH1106G::begin(uint8_t, bool)
{
    clearDisplay();
    drawBitmap((WIDTH - OE_SPLASH_WIDTH) / 2, (HEIGHT - OE_SPLASH_HEIGHT) / 2,
               oe_splash_data, OE_SPLASH_WIDTH, OE_SPLASH_HEIGHT, 1);
    return true;
}

void Adafruit_SH1106G::clearDisplay(void)
{
    std::memset(pixels, 0, sizeof(pixels));
}

static mode_context_t ctx;

static void reset(void)
{
    std::memset(&ctx, 0, sizeof(ctx));
    mode_init(&ctx);
    eeprom_set_default(&ctx);
    ctx.battery_frac = 0.8f;
}

static void main_screen(const char *name, bool blink = false)
{
    next_name = name;
    oled_update_main_menu(&ctx, blink);
}

int main(int argc, char **argv)
{
    if (argc > 1) out_dir = argv[1];

    // A release build of a board programmed with its revision
    next_name = "splash";
    oled_init("1.1.0", "G");

    reset();
    std::strcpy(ctx.module.name, "Example module");
    std::strcpy(ctx.channel_map.name, "Example map");
    next_name = "map-select";
    oled_update_map_menu(&ctx);

    // Startup state: All channels, 312.5 uV, 1 kHz sine
    reset();
    main_screen("main-default");

    reset();
    ctx.test_dest = DEST_SINGLE_CHANNEL;
    ctx.channel_idx = 12;
    ctx.selection = SELECTION_CHANNEL;
    main_screen("main-single-channel");

    reset();
    ctx.selection = SELECTION_FREQHZ;
    main_screen("main-scrolled");

    reset();
    ctx.test_dest = DEST_CYCLE_CHANNEL_FAST;
    ctx.channel_idx = 37;
    main_screen("main-cycle");

    reset();
    ctx.signal.waveform = WAVEFORM_DC;
    ctx.signal.offset_uV = 250.0f;
    ctx.selection = SELECTION_OFFSET;
    main_screen("main-dc");

    reset();
    ctx.signal.waveform = WAVEFORM_SPIKESMF;
    ctx.signal.use_scale = true;
    ctx.signal.amp_scale = 1.5f;
    ctx.selection = SELECTION_AMPLITUDE;
    main_screen("main-spikes");

    reset();
    ctx.signal.waveform = WAVEFORM_GND;
    ctx.selection = SELECTION_WAVEFORM;
    main_screen("main-ground");

    reset();
    ctx.signal.amp_rshift = 0;
    ctx.signal.offset_uV = 1000.0f;
    ctx.clipping = CLIP_HIGH;
    main_screen("main-clip-high");

    reset();
    ctx.usb_detected = true;
    main_screen("main-usb");

    // Status icons for the manual. make_screen_images.py crops "icon-" screens
    // to the top-right corner, where the firmware draws them.
    const struct { const char *name; float frac; } batteries[] = {
        {"icon-battery-4", 0.80f},
        {"icon-battery-3", 0.60f},
        {"icon-battery-2", 0.30f},
        {"icon-battery-1", 0.15f},
        {"icon-battery-0", 0.05f},
    };
    for (const auto &b : batteries)
    {
        reset();
        ctx.battery_frac = b.frac;
        main_screen(b.name);
    }

    reset();
    ctx.usb_detected = true;
    main_screen("icon-usb");

    reset();
    ctx.clipping = CLIP_HIGH;
    main_screen("icon-clip-high");

    reset();
    ctx.clipping = CLIP_LOW;
    main_screen("icon-clip-low");

    return 0;
}
