#pragma once
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

// The 1024-wide font stores R1 and L1 in the first two cells. Only read
// these cells and the uppercase R/L used for the new single-letter caps.
enum { SHOULDER_WIDTH=57, SHOULDER_HEIGHT=48, SHOULDER_BYTES=57*48*4 };

static inline bool shoulder_source(const unsigned char *rgba) {
    if (!rgba) return false;
    static const unsigned regions[][3]={{453,0,58},{453,48,58},{392,0,27},{195,48,32}};
    uint32_t hash=2166136261u;
    for (unsigned i=0;i<4;++i) {
        const unsigned *box=regions[i];
        for (unsigned row=0;row<48;++row) {
            const unsigned char *p=rgba+4*((box[1]+row)*1024+box[0]);
            for (unsigned k=0;k<box[2]*4;++k) hash=(hash^p[k])*16777619u;
        }
        if (i==0 && hash!=0x4eb0615au) return false;
    }
    return hash==0xdcde6d45u;
}

// Generate a monochrome rounded Vita key with the original typeface.
// Supersample the outline and the letter so it remains legible at HUD size.
static inline void draw_shoulder(unsigned char *key,const unsigned char *rgba,bool left) {
    const int x0=left?396:199, y0=left?6:54, width=left?19:24;
    for (int y=0;y<SHOULDER_HEIGHT;++y) for (int x=0;x<SHOULDER_WIDTH;++x) {
        unsigned alpha=0,sum=0;
        for (int dy=0;dy<2;++dy) for (int dx=0;dx<2;++dx) {
            int u=2*x+dx-57,v=2*y+dy-48;
            int a=(u<0?-u:u)-37,b=(v<0?-v:v)-16;
            if (a<0) a=0;
            if (b<0) b=0;
            int r=a*a+b*b;
            if (r>256) continue;
            unsigned gray=r>169?22:r>100?170-v:61-v/2;
            int sx=(u+width*3/4)*2, sy=(v+24)*2;
            if (sx>=0 && sx<3*width && sy>=0 && sy<96) {
                const unsigned char *ink=rgba+4*((y0+sy/3)*1024+x0+sx/3);
                unsigned coverage=ink[0]*ink[3]/255;
                if (coverage>gray) gray=coverage;
            }
            sum+=gray;
            ++alpha;
        }
        unsigned char value=alpha?sum/alpha:0;
        *key++=value; *key++=value; *key++=value; *key++=(255*alpha+2)/4;
    }
}
