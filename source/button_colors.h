#pragma once
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

// NuQFntPrintCharW skips spaces and emits two triangles per glyph. The
// supported 2D list has a 16-byte command with the vertex count at +10.
// Check the entire run before changing any of the interleaved RGBA bytes.
static inline bool tint_buttons(unsigned char *count_at,const unsigned char *end,
                                const uint16_t *codes,bool half_rgb,bool overbright) {
    if (!count_at || !end || !codes || ((uintptr_t)count_at&15)!=10) return false;
    uint16_t count;
    memcpy(&count,count_at,sizeof count);
    if (!count || count%6 || count>6*1024 ||
        (uintptr_t)end-(uintptr_t)count_at!=6u+24u*count) return false;
    uint32_t primitive;
    memcpy(&primitive,count_at-10,sizeof primitive);
    if (primitive!=4) return false;

    unsigned length=0,vertices=0;
    bool found=false;
    for (;length<1024 && codes[length];++length) {
        unsigned glyph=codes[length];
        if (glyph==32) continue;
        vertices+=6;
        if (vertices>count) return false;
        found|=glyph>=1 && glyph<=6;
    }
    if (!found || length==1024 || vertices!=count) return false;

    // Use exactly the RGB that a white Text3DEx call would emit. The game
    // can halve it at two distinct stages. Keep black shadow passes intact.
    unsigned char white=(unsigned char)(255u>>(half_rgb+!overbright));
    unsigned char *vertex=count_at+6;
    for (unsigned i=0;i<length;++i) {
        if (codes[i]==32) continue;
        if (codes[i]<=6) {
            for (unsigned k=0;k<6;++k) {
                unsigned char *rgb=vertex+24*k+12;
                if (rgb[0]|rgb[1]|rgb[2]) rgb[0]=rgb[1]=rgb[2]=white;
            }
        }
        vertex+=6*24;
    }
    return true;
}
