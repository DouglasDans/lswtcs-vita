#pragma once
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define GLUTIL_MAX_PROGRAMS 1024
#define GLUTIL_MAX_UNIFORMS 1024

static inline bool valid_uniform(unsigned program_index, int location) {
    return program_index < GLUTIL_MAX_PROGRAMS && (unsigned)location < GLUTIL_MAX_UNIFORMS;
}

// The embedded byte count excludes up to three trailing alignment bytes.
static inline bool valid_gxp(const uint8_t *bytes, size_t size) {
    if (!bytes || size < 12 || size > INT32_MAX || memcmp(bytes, "GXP\0", 4)) return false;
    uint32_t length;
    memcpy(&length, bytes + 8, sizeof length);
    return length >= 12 && length <= size && size - length < 4;
}

static inline char *join_sources(int count, const char *const *strings, const int *lengths,
                                 size_t *size) {
    if (!strings || !size || count < 1) return NULL;
    size_t total = 0;
    for (int i = 0; i < count; ++i) {
        if (!strings[i]) return NULL;
        size_t n = lengths && lengths[i] >= 0 ? (size_t)lengths[i] : strlen(strings[i]);
        if (n > INT32_MAX - total) return NULL;
        total += n;
    }
    if (!total) return NULL;
    char *out = malloc(total + 1);
    if (!out) return NULL;
    size_t used = 0;
    for (int i = 0; i < count; ++i) {
        size_t n = lengths && lengths[i] >= 0 ? (size_t)lengths[i] : strlen(strings[i]);
        memcpy(out + used, strings[i], n);
        used += n;
    }
    out[used] = '\0';
    *size = used;
    return out;
}
