#pragma once
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

// Hints_LSW in the verified Android release includes 54 definitions and a
// sentinel. The native direct-display bit bypasses only the optional UI button.
static inline unsigned direct_hints(unsigned char *table, size_t bytes) {
    enum { STRIDE = 36, COUNT = 54, DIRECT = 8 };
    if (!table || bytes != (COUNT + 1) * STRIDE) return 0;
    for (int i = 0; i <= COUNT; ++i) {
        uint16_t id;
        memcpy(&id, table + STRIDE*i, sizeof id);
        if ((i < COUNT && (id == 0 || id >= 1805)) ||
            (i == 0 && id != 356) || (i == 10 && id != 602) ||
            (i == 53 && id != 1577) || (i == COUNT && id != UINT16_MAX)) return 0;
    }
    // Negotiations can request 602 before the first layout update.
    // Provide the gamepad hint on either channel instead of indexing -1.
    unsigned char *alternate = table + STRIDE*10 + 2;
    if (alternate[0] == 255 && alternate[1] == 255)
        memcpy(alternate,table + STRIDE*10,2);
    unsigned changed = 0;
    for (int i = 0; i < COUNT; ++i) {
        unsigned char *flags = table + STRIDE*i + 4;
        if (!(*flags & DIRECT)) ++changed;
        *flags |= DIRECT;
    }
    return changed;
}

static inline int pause_native_index(int selected) {
    // Resume has its own action. Preserve the game's checks for all other rows.
    static const int mapping[] = {-1, 2, 1, 4};
    return (unsigned)selected < 4 ? mapping[selected] : -1;
}

static inline bool finish_choice(int before, int after, float remaining, bool cancelling) {
    // Never choose the character. Only advance a previously validated selection
    // once the original animation is over, and let native cancellation win.
    return !cancelling && before == 1 && after == 1 && remaining <= 0 && remaining > -1;
}

static inline bool hide_nav_arrow(const char *glyph, int menu, bool cutscene) {
    if (cutscene || !glyph || strcmp(glyph, "<<")) return false;
    return menu == 5 || menu == 6 || menu == 15 || menu == 17 ||
           menu == 25 || menu == 26 || menu == 30 || menu == 31;
}

// These two Android hints point at MechTouchUIPlayerButton. Their activation
// callback draws a pulse. Preserve the condition, text and direct-display bit.
static inline bool remove_portrait_pulses(unsigned char *table, size_t bytes, uint32_t pulse) {
    if (!table || bytes != 55*36 || !pulse) return false;
    for (unsigned i=35; i<=36; ++i) {
        uint16_t ids[2];
        uint32_t callback;
        memcpy(ids,table+i*36,sizeof ids);
        memcpy(&callback,table+i*36+24,4);
        if (ids[0]!=1524+i-35 || ids[1]!=ids[0] || callback!=pulse) return false;
    }
    for (unsigned i=35; i<=36; ++i) memset(table+i*36+24,0,4);
    return true;
}
