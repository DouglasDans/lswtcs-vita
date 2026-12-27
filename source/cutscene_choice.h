#pragma once
#include "pause_controls.h"

typedef struct {
    int (*viewer_active)(void);
    const int *level;
    const unsigned char *gameplay;
} CutsceneChoice;

// Match the three alternatives in the native Skip row (0x1960c0..0x196108).
// Level zero is valid. A blocked Skip still allows Circle to resume.
static inline bool cutscene_labels(char *out, size_t size, char **table, const void *menu,
                                   const CutsceneChoice *choice, int measuring, int alpha) {
    if (measuring || alpha<=0) return false;
    if (menu && choice->viewer_active) {
        int16_t focus;
        memcpy(&focus,(const unsigned char *)menu+10,sizeof focus);
        if (focus==1 && *choice->level==-1 && !*choice->gameplay && !choice->viewer_active())
            return action_labels(out,size,table,-1,706);
    }
    return pause_labels(out,size,table,measuring,alpha);
}
