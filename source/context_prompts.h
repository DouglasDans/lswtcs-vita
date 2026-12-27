#pragma once
#include "face_icons.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

// -1 denotes a deliberately absent action. Never replace a missing string
// with an invented command or display a partial translated instruction.
static inline bool action_labels(char *out, size_t size, char **strings, int x, int back) {
    if (!out || size < 5 || !strings || (x == -1 && back == -1)) return false;
    if (x != -1 && (x <= 0 || x >= 1805 || !strings[x] || !*strings[x])) return false;
    if (back != -1 && (back <= 0 || back >= 1805 || !strings[back] || !*strings[back])) return false;
    int n;
    if (x == -1) n = snprintf(out, size, "%s  %s", circle_label(), strings[back]);
    else if (back == -1) n = snprintf(out, size, "%s  %s", cross_label(), strings[x]);
    else n = snprintf(out, size, "%s  %s      %s  %s",cross_label(), strings[x], circle_label(), strings[back]);
    return n > 0 && (size_t)n < size;
}

typedef struct {
    const int *arcade, *level, *level_count, *area_count;
    const unsigned char *const *levels, *const *areas;
} BonusDisplay;

// MenuUpdateBonusMode (0x22b744..94) checks the level's signed area ID
// and bit 0 of the area flags before it opens character selection.
static inline bool bonus_level_selectable(const BonusDisplay *display) {
    if (!display || !display->level || !display->level_count || !display->area_count ||
        !display->levels || !display->areas) return false;
    int level = *display->level;
    if (level < 0 || level >= *display->level_count || level > INT32_MAX / 324 ||
        !*display->levels || !*display->areas) return false;
    int area = (int8_t)(*display->levels)[(size_t)level * 324 + 175];
    return area >= 0 && area < *display->area_count &&
           ((*display->areas)[(size_t)area * 156 + 123] & 1);
}

// Only Arcade encodes Select availability in alpha. The regular bonus
// menu always supplies 0.333, even when Cross starts Free Play.
static inline bool bonus_legend(char *out, size_t size, char **strings, uintptr_t site,
                                int menu, int player, int partner, int x, int back,
                                float alpha, const BonusDisplay *display) {
    if (site != 0x22bea8 || menu != 16 || !player || partner || x != 726 || back != 727 ||
        (alpha != 0.333f && alpha != 1.0f) || !display || !display->arcade) return false;
    bool select = *display->arcade ? alpha == 1.0f : bonus_level_selectable(display);
    return action_labels(out, size, strings, select ? x : -1, back);
}

// DrawShopPrompts sends 0.25 for an unavailable Buy action (0x2b62e8).
// UpdateShop still accepts Back, so keep that one action legible.
static inline bool cantina_back_only(char *out, size_t size, char **strings, uintptr_t site,
                                     int menu, int player, int partner, int x, int back, float alpha) {
    return site==0x2b6380 && menu==13 && player && !partner && x==834 && back==727 &&
           alpha==0.25f && action_labels(out,size,strings,-1,back);
}

static inline bool hide_cantina_arrow(const char *glyph, int menu, bool controller,
                                      bool cutscene, bool back_available) {
    return menu==13 && controller && !cutscene && back_available && glyph && !strcmp(glyph,"<<");
}

// DrawStatusScreen checks +0xb2, and Prompt_LSW_Draw passes +0xa4/+0xa5
// as player flags. Only the solo results prompt has Select without Back.
static inline bool hide_status_arrow(const char *glyph, int menu, bool connected,
                                     bool paused, bool cutscene, const unsigned char *packet) {
    return menu==1024 && connected && !paused && !cutscene && packet &&
           packet[0xb2] && packet[0xa4] && !packet[0xa5] && glyph && !strcmp(glyph,"<<");
}

// ARM return sites in the supported release, relative to the library base.
// The cantina supplies its own context-sensitive label and opacity.
static inline bool status_legend(char *out, size_t size, char **strings, uintptr_t site,
                                 int menu, int active, int partner, int x, int back) {
    if (!active || partner || (menu >= 20 && menu <= 24)) return false;
    // Prompt_LSW_Update opens 1024 at 0x26475c. Only its paired draw call
    // may supply the single-player legend inside the system menu range.
    if (menu >= 1000 && !(menu == 1024 && site == 0x264bd4)) return false;
    switch (site) {
        case 0x264bd4: // Prompt_LSW_Draw
        case 0x25f6e8: // Prompt_Draw
            if (x != 726 || back != -1) return false;
            break;
        case 0x2b6380: // DrawShopPrompts (cantina only)
            break;
        default: return false;
    }
    return action_labels(out, size, strings, x, back);
}

static inline bool storage_legend(char *out, size_t size, char **strings, int menu, bool no_cancel) {
    switch (menu) {
        case 1000: return action_labels(out, size, strings, 726, no_cancel ? -1 : 727);
        case 1008: case 1012: case 1013: case 1016: case 1017:
            return action_labels(out, size, strings, 726, 727);
        default: return false;
    }
}
