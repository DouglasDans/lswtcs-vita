#pragma once
#include "pause_controls.h"

// The restricted Extras branch at 0x19487c..0x1948bc passes half MenuA.
// The same conditions reject Select at 0x194e30..0x194e88. Preserve the
// native decision, including during a fade, without querying mission state.
static inline bool pause_focus_labels(char *line, size_t size, char **table,
                                      const void *menu, int extras_alpha,
                                      int measuring, int alpha) {
    if (measuring || alpha<=0) return false;
    if (menu && extras_alpha==alpha/2) {
        int16_t focus;
        // The visible cursor (+10) can move before the input snapshot (+52).
        memcpy(&focus,(const unsigned char *)menu+10,sizeof focus);
        if (focus==1) return action_labels(line,size,table,-1,706);
    }
    return pause_labels(line,size,table,measuring,alpha);
}
