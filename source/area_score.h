#pragma once
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

// Both coin directives in Area_Configure write their parsed value, then
// converge on a mobile-only second store of 40000 for DOGFIGHT_ADATA.
// Suppress just that store in the staged image. Keep the original parser,
// area selection, save data, and device profile intact.
enum { SCORE_START=0x48a570, SCORE_LENGTH=0x10c0, SCORE_STORE=0x48b05c };

static inline bool area_score_image(void *image,size_t size) {
    if (!image || size!=6910112) return false;
    unsigned char *data=image;
    uint32_t hash=2166136261u;
    for (unsigned i=0;i<SCORE_LENGTH;i++) hash=(hash^data[SCORE_START+i])*16777619u;
    if (hash!=0xadaaae8bu) return false;
    const unsigned char original[]={0x00,0x00,0x81,0x05};
    const unsigned char nop[]={0x00,0xf0,0x20,0xe3};
    if (memcmp(data+SCORE_STORE,original,sizeof original)) return false;
    memcpy(data+SCORE_STORE,nop,sizeof nop);
    return true;
}
