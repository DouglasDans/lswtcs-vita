#pragma once
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

// Process keeps its original warm-up, menu gates and five-tick cadence.
// Skip the recurring tag scan only when TestForController selects physical
// input. Touch input enters the shared loop test at index zero. The cached
// player list remains PC-relative to the original load at 0x46c5d0.
enum { PORTRAIT_SITE=0x46c5bc };
static const uint32_t portrait_gate[]={
    0xebfe26f0, // bl TestForController
    0xe3500000, // cmp r0,#0
    0x1affff92, // bne 0x46c414
    0xe59f4280, // ldr r4,[pc,#0x280]
    0xe2896f53, // add r6,r9,#332
    0xe79f4004, // ldr r4,[pc,r4]
    0xe2895010, // add r5,r9,#16
    0xe3a07000, // mov r7,#0
    0xe3019084, // movw r9,#4228
    0xea000008  // b 0x46c608
};

static inline uint32_t portrait_signature(const unsigned char *p,size_t n) {
    uint32_t h=2166136261u;
    for (size_t i=0;i<n;i++) h=(h^p[i])*16777619u;
    return h;
}

static inline bool portrait_image(void *image,size_t size) {
    if (!image || size!=6910112) return false;
    unsigned char *data=image;
    if (portrait_signature(data+0x46c2c8,0x58c)!=0x1f37e8bbu ||
        portrait_signature(data+0x3f6184,0x34)!=0xa9b10e38u) return false;
    memcpy(data+PORTRAIT_SITE,portrait_gate,sizeof portrait_gate);
    return true;
}
