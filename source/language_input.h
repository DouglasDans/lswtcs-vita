#pragma once
#include <stdbool.h>

enum { LANG_UP = 1, LANG_DOWN = 2, LANG_OK = 4 };
typedef struct {
    unsigned previous;
    int index;
    bool ready, confirm;
} LanguageInput;

static inline int language_step(LanguageInput *s, int count, unsigned buttons, int current) {
    unsigned pressed = buttons & ~s->previous;
    s->previous = buttons;
    s->confirm = false;
    if (count <= 0 || count > 32 || current < 0 || current >= count) {
        s->ready = false;
        return -1;
    }
    // Respect movement the engine already handled before this callback.
    if (s->ready && s->index == current) {
        if ((buttons & 3) == LANG_UP && (pressed & LANG_UP))
            current = (current + count - 1) % count;
        if ((buttons & 3) == LANG_DOWN && (pressed & LANG_DOWN))
            current = (current + 1) % count;
    }
    s->confirm = s->ready && (pressed & LANG_OK);
    s->index = current;
    s->ready = true;
    return current;
}
