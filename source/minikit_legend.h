#pragma once
#include "context_prompts.h"

typedef struct {
    const unsigned char *packet;
    const float *wait;
    const int *left, *right, *count, *current;
    const unsigned char *const *areas;
    const int16_t *exit_id;
} KitDisplay;

static inline bool kit_controls(const KitDisplay *k, char **table, bool paused, bool measuring) {
    return k->wait && !paused && !measuring && k->packet[4] && !k->packet[5] &&
        *k->exit_id==709 && table && table[709] && *table[709];
}

// Hub_UpdateKit scans ADataList for another entry with the minikit flag.
// Keep Exit available even when there is no other model to cycle to.
static inline bool kit_can_change(const KitDisplay *k) {
    int count=*k->count, current=*k->current;
    const unsigned char *areas=*k->areas;
    if (!areas || count<=1 || count>INT32_MAX/156 || current<0 || current>=count ||
        *k->left!=5 || *k->right!=10 || !(areas[current*156+122]&16)) return false;
    for (int i=0; i<count; ++i)
        if (i!=current && (areas[i*156+122]&16)) return true;
    return false;
}

static inline bool kit_labels(char *line, size_t size, const KitDisplay *k, char **table) {
    // 0x221cdc bypasses both shoulder input and physical Cancel while moving.
    if (*k->wait>0.0f) return false;
    if (table[832] && *table[832] && kit_can_change(k)) {
        int n=snprintf(line,size,"%s %s  %s      %s  %s",shoulder_label(true),
                       shoulder_label(false),table[832],circle_label(),table[709]);
        if (n>0 && (size_t)n<size) return true;
    }
    return action_labels(line,size,table,-1,709);
}
