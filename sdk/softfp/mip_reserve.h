#pragma once
#include <stddef.h>
#include <stdint.h>

// ETC1 uses one eight-byte block even for the last 2x2 and 1x1 levels.
// Wait for level one before reserving the tail. Most single-level textures
// have no mip chain, even at 1024x1024.
static inline size_t etc1_chain_bytes(unsigned width,unsigned height) {
    if (!width || !height || width>1024 || height>1024 ||
        (width&(width-1)) || (height&(height-1))) return 0;
    size_t bytes=0;
    for (;;) {
        bytes+=((width+3)/4)*((height+3)/4)*8;
        if (width==1 && height==1) return bytes;
        if (width>1) width/=2;
        if (height>1) height/=2;
    }
}

static inline void *etc1_grow(void *data,size_t capacity,size_t required,unsigned level,
                             unsigned width,unsigned height,void *(*resize)(void *,size_t)) {
    if (data && capacity>=required) return data;
    if (level==1) {
        size_t reserve=etc1_chain_bytes(width,height);
        if (reserve>required) {
            void *next=resize(data,reserve);
            if (next) return next;
        }
    }
    // Preserve the existing exact-size request and cross-pool fallback.
    return resize(data,required);
}

#include <stdbool.h>
#include <string.h>

// Vita linear mip rows are at least eight pixels wide. The source is
// tightly packed RGBA8, including the final 4x4, 2x2 and 1x1 images.
typedef struct {
    size_t offset, bytes, total;
    unsigned edge, stride;
} RgbaMip;

static inline bool rgba_mip_layout(RgbaMip *layout,unsigned base,unsigned height,
                                   int level,unsigned width,unsigned rows) {
    if (!layout || (base!=128 && base!=256) || height!=base ||
        level<1 || level>8 || !width || width!=rows || width!=(base>>level)) return false;
    size_t total=0,offset=0;
    for (unsigned edge=base;edge;edge>>=1) {
        if (edge==width) offset=total;
        total+=(edge<8?8:edge)*4*edge;
    }
    unsigned stride=(width<8?8:width)*4;
    *layout=(RgbaMip){offset,stride*width,total,width,stride};
    return true;
}

static inline bool rgba_mip_copy(const RgbaMip *layout,void *data,size_t capacity,const void *src) {
    if (!data || !src || capacity<layout->total) return false;
    unsigned char *dst=(unsigned char *)data+layout->offset;
    unsigned row=layout->edge*4;
    if (layout->stride==row) {
        memcpy(dst,src,layout->bytes);
    } else {
        const unsigned char *pixels=(const unsigned char *)src;
        for (unsigned y=0;y<layout->edge;y++,dst+=layout->stride,pixels+=row) {
            memcpy(dst,pixels,row);
            for (unsigned x=row;x<layout->stride;x+=4) memcpy(dst+x,pixels+row-4,4);
        }
    }
    return true;
}
