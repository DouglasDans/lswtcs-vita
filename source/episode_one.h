#pragma once
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

// Select the existing normal encounter paths only in GunganA_Update and
// the PodRace sniper initializer. Keep the device tier and graphics intact.
static inline uint32_t encounter_hash(const unsigned char *src, size_t size) {
    uint32_t h=2166136261u;
    for (size_t i=0; i<size; ++i) h=(h^src[i])*16777619u;
    return h;
}

static inline bool episode_one_image(void *image, size_t size) {
    if (!image || size!=6910112) return false;
    unsigned char *data=image;
    const unsigned char *gungan=data+0x272bc4, *race=data+0x276b90;
    if (encounter_hash(gungan,0x228)!=0x6f8233b0u ||
        encounter_hash(race,0x1b4)!=0x0c6c59f3u) return false;
    static const struct { unsigned offset; uint32_t load, normal; } sites[]={
        {0x272c20,0xe5960000,0xe3a00000}, // spawn interval
        {0x272c70,0xe5960000,0xe3a00000}, // wildlife and enemy limits
        {0x272d80,0xe5961000,0xe3a01000}, // spawned actor flags
        {0x276bc8,0xe5911000,0xe3a01000}  // active sniper limit
    };
    const unsigned count=sizeof sites/sizeof *sites;
    for (unsigned i=0; i<count; ++i)
        if (memcmp(data+sites[i].offset,&sites[i].load,4)) return false;
    for (unsigned i=0; i<count; ++i)
        memcpy(data+sites[i].offset,&sites[i].normal,4);
    if (encounter_hash(gungan,0x228)==0x0aa334a0u &&
        encounter_hash(race,0x1b4)==0xa6a2cbb4u) return true;
    for (unsigned i=0; i<count; ++i)
        memcpy(data+sites[i].offset,&sites[i].load,4);
    return false;
}
