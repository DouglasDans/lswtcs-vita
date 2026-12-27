#pragma once
#include <stdbool.h>
#include <stdint.h>

// Redirect only the localized label lookup. Leave language registration intact.
static inline bool console_start_slot(uintptr_t *slot, bool is_global,
                                      uintptr_t touch, uintptr_t start) {
    if (!is_global || !touch || !start || touch == start || *slot != touch) return false;
    *slot = start;
    return true;
}
