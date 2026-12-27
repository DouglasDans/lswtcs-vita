#pragma once
#include <stdbool.h>
#include <stdint.h>

// Vita: D-pad 0x00f0, Circle 0x2000. Android: D-pad 0xf000, cancel 0x20.
// A release between ReadPad and the Vita peek must not erase the press
// already latched by the game. Never infer a press from a held button alone.
static inline bool picker_cancel_input(uint32_t vita, uint32_t mirror, uint32_t edge,
                                       uint32_t held) {
    if (mirror!=edge || (edge & ~0xf000u)!=0x20u) return false;
    uint32_t now=vita & ~0x00f0u;
    uint32_t sampled=held & ~0xf000u;
    if (now && now!=0x2000u) return false;
    if (sampled && sampled!=0x20u) return false;
    return now==0x2000u || sampled==0x20u;
}
