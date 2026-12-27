#pragma once
#include <stdbool.h>
#include <stdint.h>

enum { SHADER_TEXT_CAPACITY=0x4000 };

// LoadShaderSource checks for sampler names before terminating its scratch
// string. Mark the end immediately before the game reads exactly this size.
// The buffer is reused between loads. No other file call may touch it.
static inline bool shader_prepare_text(char *buffer,uintptr_t site,int size) {
    if (!buffer || site!=0x5bf150 || size<=0 || size>=SHADER_TEXT_CAPACITY) return false;
    buffer[size]=0;
    return true;
}
