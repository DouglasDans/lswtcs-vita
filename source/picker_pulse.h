#pragma once
#include <stdbool.h>
#include <stdint.h>

// Only the recurring tap cue over the idle single-player portrait.
static inline bool hide_picker_pulse(uintptr_t site, bool alternate, bool solo,
                                     int choice, bool controller, bool cutscene) {
    return site == 0x21bfd8 && !alternate && solo && choice == 0 && controller && !cutscene;
}

// MechTouchUIPlayerButton cues a newly available touch target during play.
static inline bool hide_portrait_pulse(uintptr_t site, bool alternate, int menu,
                                       bool controller, bool paused, bool cutscene) {
    return site == 0x46c5fc && !alternate && menu == -1 && controller && !paused && !cutscene;
}
