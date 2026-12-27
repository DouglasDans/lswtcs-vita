#pragma once
#include <stdbool.h>
#include <string.h>

static inline bool hide_mobile_prompt(const char *glyph, bool paused, bool cutscene, int menu) {
    if (!glyph || cutscene) return false;
    if (paused && menu == 2) return strcmp(glyph, ">") == 0;
    return !paused && menu == -1 && strcmp(glyph, "II") == 0;
}

static inline bool hide_connection_row(const char *text, const char *connected, bool paused, int menu) {
    return paused && menu == 2 && text && text == connected;
}

// Menu 3 handles Cancel at 0x195128. The storage dialogs have their own
// verified legends. Leave every other dialog and cutscene to its handler.
static inline bool hide_dialog_arrow(const char *glyph, int menu, bool controller,
                                     bool cutscene, bool confirm_ready, bool storage_ready) {
    if (!controller || cutscene || !glyph || strcmp(glyph, "<<")) return false;
    switch (menu) {
        case 3: return confirm_ready;
        case 1000: case 1008: case 1012: case 1013: case 1016: case 1017:
            return storage_ready;
        default: return false;
    }
}
