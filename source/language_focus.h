#pragma once
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

// UpdateMenu copies the signed cursor at +10 into +52 on every frame
// (0x3f5fc8..0x3f5ff8). Persist fallback movement in that same cursor.
// Native vertical edges keep priority, including when stopped at a boundary.
static inline bool language_sync_focus(void *menu, int count, int current, int next) {
    if (count<1 || count>32 || (unsigned)current>=(unsigned)count ||
        (unsigned)next>=(unsigned)count) return false;
    unsigned char *bytes=menu;
    int16_t cursor[6];
    uint32_t vertical[2];
    memcpy(cursor,bytes+8,sizeof cursor);
    memcpy(vertical,bytes+0x54,sizeof vertical);
    if (vertical[0] || vertical[1] || cursor[0] || cursor[1]!=current ||
        cursor[2] || cursor[3] || cursor[4] || cursor[5]!=count-1) return false;
    int16_t focus=(int16_t)next;
    memcpy(bytes+10,&focus,sizeof focus);
    return true;
}
