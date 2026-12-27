#pragma once
#include <stdint.h>

// The Vita clock wraps. Only the elapsed part of the current playing interval
// belongs to playback, never the time spent paused.
static inline uint32_t play_elapsed(uint32_t accumulated, uint32_t since, uint32_t now) {
    return accumulated + (now - since);
}
