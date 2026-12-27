#pragma once
#include "context_prompts.h"

typedef int (*ExtraFlags)(int, unsigned);

// MenuUpdateExtras (0x191e50..0x191ea8) gates a toggle on ownership
// and a bonus-area restriction. Back works regardless of the focused row.
static inline bool extras_legend(char *out, size_t size, char **strings, int focus,
                                 const uint32_t *owned, int bonus, ExtraFlags flags) {
    if ((unsigned)focus >= 44 || !strings || !owned || !flags) return false;
    bool change = (owned[focus / 32] & (1u << (focus % 32))) &&
                  (!bonus || !flags(focus, 0x200000)) && strings[832] && *strings[832];
    return action_labels(out, size, strings, change ? 832 : -1, 727);
}
