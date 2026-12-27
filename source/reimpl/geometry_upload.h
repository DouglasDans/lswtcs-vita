#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

enum { GEOMETRY_OFFSET = 0x567b4c, GEOMETRY_BYTES = 0xabc };

// NuIOSDLGeomCallback, geometry type 6: the non-null data check precedes
// two consecutive uploads to the same VBO. Only the first has no payload.
static inline bool geometry_orphan(uintptr_t caller, unsigned target, int size,
                                    const void *data, unsigned usage) {
    return caller == 0x568184 && target == 0x8892 && usage == 0x88e8 &&
           size > 0 && data == NULL;
}

static inline bool geometry_callback_valid(const uint8_t *code, size_t available) {
    if (!code || available < GEOMETRY_BYTES) return false;
    uint32_t hash = 2166136261u;
    for (size_t i = 0; i < GEOMETRY_BYTES; ++i)
        hash = (hash ^ code[i]) * 16777619u;
    return hash == 0x1534fd1du;
}
