#pragma once
#include <stdbool.h>
#include <stdatomic.h>
#include <stdint.h>
#include <string.h>

// Android 2.0.2.02, Hints_LSW. Only the two automatic portrait conditions
// are redirected. Hint_SetHintFromId and the native Tag_UpdateHint stay intact.
enum { HINT_TAG_ROW=10*36, HINT_STORY_ROW=35*36, HINT_FREE_ROW=36*36 };
typedef struct {
    unsigned char *rows;
    int (*condition)(unsigned char *);
    int (*connected)(void);
    const int *column;
    char ***strings;
} PortraitHints;
static PortraitHints portrait_hints;
// Session-only evidence of a physical swap, independent of save completion.
static atomic_bool freeplay_switched;

static inline bool portrait_rows_match(const unsigned char *table, size_t bytes, uintptr_t base) {
    if (!table || bytes!=55*36) return false;
    static const struct { unsigned offset, id, callback; } checks[] = {
        {HINT_TAG_ROW,602,0x1b7e44}, {HINT_STORY_ROW,1524,0x29e640}, {HINT_FREE_ROW,1525,0x29e640}
    };
    for (unsigned i=0; i<3; ++i) {
        const unsigned char *row=table+checks[i].offset;
        uint16_t ids[2];
        uint32_t callback;
        memcpy(ids,row,sizeof ids);
        memcpy(&callback,row+20,4);
        if (ids[0]!=checks[i].id || ids[1]!=ids[0] || !(row[4]&8) ||
            callback!=base+checks[i].callback) return false;
    }
    return true;
}

static int automatic_portrait_hint(unsigned char *row) {
    const PortraitHints *p=&portrait_hints;
    int eligible=p->condition(row);
    if (!eligible || *p->column!=0 || !p->connected()) return eligible;
    bool story=row==p->rows+HINT_STORY_ROW;
    if (!story && row!=p->rows+HINT_FREE_ROW) return eligible;

    // DrawHint_LSW sets bit 6 only at full opacity (0x29dc4c..54).
    // NewGame clears it through Hint_ClearHintsAndDoneFlags (0x4f029c).
    // Leave the save's completion bytes and cooldown entirely engine-owned.
    if (row[4]&0x40) return 0;
    if (!story && atomic_load_explicit(&freeplay_switched,memory_order_relaxed)) return 0;
    const unsigned char *tag=p->rows+HINT_TAG_ROW;
    if (story && (tag[4]&0x40)) {
        char **t=*p->strings;
        if (t && t[602] && *t[602] && t[1524] && !strcmp(t[602],t[1524])) return 0;
    }
    return eligible;
}

static inline void install_portrait_hints(unsigned char *table, size_t bytes, uintptr_t base,
                                          int (*connected)(void), const int *column, char ***strings) {
    if (sizeof(uintptr_t)!=4 || !connected || !column || !strings ||
        !portrait_rows_match(table,bytes,base)) return;
    portrait_hints=(PortraitHints){table,(int (*)(unsigned char *))(base+0x29e640),
                                    connected,column,strings};
    uintptr_t condition=(uintptr_t)automatic_portrait_hint;
    memcpy(table+HINT_STORY_ROW+20,&condition,4);
    memcpy(table+HINT_FREE_ROW+20,&condition,4);
}
