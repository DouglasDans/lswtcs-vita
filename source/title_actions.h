#pragma once
#include "context_prompts.h"

typedef struct {
    const unsigned char *menus;
    const int *level;
    const float *timer;
    const int *demo;
} TitleActions;

// Menu 0 pushes the main menu at 0x1946b0. Only advertise Back on that
// stack, and wait for the title intro and the native input transition.
static inline bool title_action_labels(char *out, size_t size, const TitleActions *t,
        const unsigned char *menu, char **strings, const char *legal) {
    if (!t->level || *t->level!=1 || menu!=t->menus+0x268c || *t->demo ||
        !(*t->timer>=4.0f) || !legal || !*legal) return false;
    int16_t parent;
    uint32_t blocked;
    float active,elapsed,duration;
    memcpy(&parent,t->menus+20,sizeof parent);
    memcpy(&active,menu+4,sizeof active);
    memcpy(&elapsed,menu+0x18,sizeof elapsed);
    memcpy(&duration,menu+0x1c,sizeof duration);
    memcpy(&blocked,menu+0xd8,sizeof blocked);
    if (parent!=0 || blocked || !(active>0) || !(elapsed>=duration)) return false;
    char actions[112];
    if (!action_labels(actions,sizeof actions,strings,726,727)) return false;
    int n=snprintf(out,size,"%s      %s  %s",actions,triangle_label("Triangle"),legal);
    return n>0 && (size_t)n<size;
}
