#pragma once
#include <stdbool.h>
#include <stdint.h>

// Native panel coordinates, with the origin at the center of the 960x544 display.
#define HUD_COIN_X (-0.6500f)
#define HUD_TEXT_X (-0.6125f)
#define HUD_STATS_Y 0.710f
#define HUD_ROW_DY 0.105f
#define HUD_TEXT_SCALE 0.76f
#define HUD_COIN_SCALE 0.62f

// Return sites inside DrawPanel for Android 2.0.2.02. Leave results screens alone.
static inline bool hud_total_site(uintptr_t delta) {
    return delta == 0xe80 || delta == 0x14c8 || delta == 0x1a54;
}

static inline bool hud_draw_stud(bool second, bool drew_first) {
    return !second || !drew_first;
}
