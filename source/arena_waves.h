#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Jedi Battle B, Android 2.0.2.02. The three early waves have seven
// PHASE locators each. Later waves use two groups of three. The mobile
// profile reduces both the spawn limit and the objective/HUD counters.
// Match those six constants as a unit, without raising crowd density.
enum { ARENA_START=0x27c7c0, ARENA_LENGTH=0x2058, ARENA_IMAGE_BYTES=6910112 };

static inline uint32_t arena_signature(const unsigned char *scene) {
    uint32_t h=2166136261u;
    for (size_t i=0;i<ARENA_LENGTH;++i) h=(h^scene[i])*16777619u;
    return h;
}

static inline bool arena_adjust(unsigned char *scene,size_t length) {
    static const struct { uint16_t offset; uint8_t before,after; } changes[]={
        {0x0bec,4,6}, // completion threshold
        {0x0d58,5,7}, // early PHASE locator limit
        {0x0fe4,4,6}, // target selection
        {0x1ba4,4,6}, // target defeat tracking
        {0x1d98,4,6}, {0x1e20,4,6} // panel total and draw loop
    };
    const size_t count=sizeof changes/sizeof changes[0];
    if (!scene || length!=ARENA_LENGTH || arena_signature(scene)!=0xe940c2d9u) return false;
    for (size_t i=0;i<count;++i)
        if (scene[changes[i].offset]!=changes[i].before) return false;
    for (size_t i=0;i<count;++i) scene[changes[i].offset]=changes[i].after;
    if (arena_signature(scene)==0xa0b6b5bdu) return true;
    for (size_t i=0;i<count;++i) scene[changes[i].offset]=changes[i].before;
    return false;
}

// Called only on the private staging copy after the supported file check.
static inline bool arena_image(void *image,size_t bytes) {
    return image && bytes==ARENA_IMAGE_BYTES &&
           arena_adjust((unsigned char *)image+ARENA_START,ARENA_LENGTH);
}
