#pragma once
#include "face_icons.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static inline bool hide_virtual_arrow(const char *glyph, int menu, bool cutscene, bool controller) {
    if (!glyph || !controller) return false;
    // The paused cutscene menu already provides physical Resume and Skip rows.
    if (menu == 27) return !strcmp(glyph, ">");
    if (cutscene || strcmp(glyph, "<<")) return false;
    return menu == 1 || menu == 4 || menu == 8 || menu == 12 ||
           menu == 16 || menu == 18 || menu == 19;
}

static inline bool touch_ring_site(uintptr_t offset) {
    // LR after the three Android 2.0.2.02 calls from Tag, Button and Stick.
    return offset == 0x4701e4 || offset == 0x5b66c0 || offset == 0x5b6910;
}

static inline bool main_options_action(int id, int selected, int accepted, int cancelled, bool ready) {
    return id == 1 && selected == 2 && accepted && !cancelled && ready;
}

static inline bool controller_legend(char *out, size_t capacity, char **strings, int menu,
                                      int player, int partner, int select_id, int back_id) {
    // Free Play (17) has a dedicated prompt driven by its selection phase.
    if (menu != 8 && menu != 15 && menu != 16 && menu != 18) return false;
    if (!player || partner || !strings || select_id <= 0 || select_id >= 1805 ||
        back_id <= 0 || back_id >= 1805) return false;
    const char *select = strings[select_id], *back = strings[back_id];
    if (!select || !*select || !back || !*back) return false;
    int n = snprintf(out, capacity, "%s  %s      %s  %s",cross_label(), select, circle_label(), back);
    return n > 0 && (size_t)n < capacity;
}
