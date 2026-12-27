#pragma once
#include "sound_option.h"
#include <stdbool.h>
#include <stdio.h>

static inline bool volume_can_step(int level, bool right) {
    return sound_step(level,!right,right)!=level;
}

// Use the same limits as the input handler and the footer. At the endpoints
// only the direction that changes the effects volume should be visible.
static inline bool volume_label(char *out, size_t size, const char *name, int level) {
    if (!name || !*name || (unsigned)level>10) return false;
    int n;
    if (!volume_can_step(level,false)) n=snprintf(out,size,"%s   %d / 10 >",name,level);
    else if (!volume_can_step(level,true)) n=snprintf(out,size,"%s   < %d / 10",name,level);
    else n=snprintf(out,size,"%s   < %d / 10 >",name,level);
    return n>0 && (size_t)n<size;
}
