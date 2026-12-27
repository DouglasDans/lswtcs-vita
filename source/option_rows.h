#pragma once
#include <stdbool.h>
#include <stdint.h>

// Return address of the second GameDrawMenuEntry call in menu 25.
static inline bool replace_control_row(uintptr_t site, bool enabled) {
    return enabled && site == 0x195f38;
}

static inline bool volume_row(int selected, bool cancelled, bool enabled) {
    return enabled && selected == 1 && !cancelled;
}
