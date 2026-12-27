#pragma once
#include "console_flow.h"
#include "context_prompts.h"

enum { PAUSE_NATIVE=-3, PAUSE_RESUME=-2, PAUSE_IGNORE=-1 };

// Only the top-level solo pause screen lacks native cancel handling.
// Give Back priority so Cross + Circle can never select a quit action.
static inline int pause_command(int id, bool solo, int row, int accept, int cancel) {
    if (id!=2 || !solo || (!accept && !cancel)) return PAUSE_NATIVE;
    if (cancel || row==0) return PAUSE_RESUME;
    return pause_native_index(row);
}

static inline bool pause_labels(char *out, size_t size, char **table, int measuring, int alpha) {
    return !measuring && alpha>0 && action_labels(out,size,table,726,706);
}
