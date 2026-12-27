#pragma once
#include "face_icons.h"
#include <string.h>

// CustomiserMenu_Update, 0x22f0b8..0x22f438. The nine lists, their counts,
// and the availability callback are ARM32 data. Never run the randomizer here.
static inline bool editor_random_available(const void *character) {
    if (!character) return false;
    const unsigned char *data=character;
    uint32_t callback, lists[9];
    int32_t counts[9];
    memcpy(&callback,data+0x170,sizeof callback);
    if (!callback) return false;
    memcpy(lists,data+0x24,sizeof lists);
    memcpy(counts,data+0x48,sizeof counts);
    bool available=false;
    for (int i=0; i<9; ++i) {
        if (counts[i]>0 && !lists[i]) return false;
        if (counts[i]>1) available=true;
    }
    return available;
}

static inline bool editor_action_labels(char *line, size_t size, char **t, bool random) {
    if (!t || !t[76] || !*t[76]) return false;
    int n=random && t[83] && *t[83]
        ? snprintf(line,size,"%s  %s      %s  %s",cross_label(),t[76],square_label("Square"),t[83])
        : snprintf(line,size,"%s  %s",cross_label(),t[76]);
    return n>0 && (size_t)n<size;
}
