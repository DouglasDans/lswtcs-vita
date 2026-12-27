#pragma once
#include "pause_controls.h"

enum { PAUSE_HINTS = -4 };

// NewMenu derives the last cursor position from the number of measured rows.
// Keep the four-row mapping when Hints was unavailable at measurement time.
static inline bool pause_five_rows(const void *menu) {
    int16_t last;
    memcpy(&last,(const unsigned char *)menu+18,sizeof last);
    return last==4;
}

static inline int pause_choice(int id, bool solo, int row, int accept, int cancel, bool five) {
    if (five && id==2 && solo && accept && !cancel && row==3) return PAUSE_HINTS;
    return pause_command(id,solo,five && row==4 ? 3 : row,accept,cancel);
}

static inline bool pause_hints_ready(const void *menu) {
    const unsigned char *data=menu;
    int16_t focus;
    int blocked;
    float active,elapsed,duration;
    memcpy(&focus,data+10,sizeof focus);
    memcpy(&active,data+4,sizeof active);
    memcpy(&elapsed,data+0x18,sizeof elapsed);
    memcpy(&duration,data+0x1c,sizeof duration);
    memcpy(&blocked,data+0xd8,sizeof blocked);
    return focus==3 && !blocked && active>0 && elapsed>=duration;
}
