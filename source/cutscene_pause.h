#pragma once
#include <stdbool.h>
#include <string.h>

// Only a physical Circle edge can override Skip. Keep touch cancellation,
// remapped controls and all other menus on their original paths.
static inline bool cutscene_resume(int menu, bool solo, bool paused, bool cut,
                                    int cancelled, int cancel_mask) {
    return menu==27 && solo && paused && cut && cancelled==0x20 && cancel_mask==0x20;
}

static inline bool cutscene_start(const char *glyph, int menu, bool solo, bool paused,
                                  bool cut, bool alternate, int start_mask) {
    return menu==-1 && solo && !paused && cut && !alternate && start_mask==0x800 &&
           glyph && !strcmp(glyph,"II");
}
