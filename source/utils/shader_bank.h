#pragma once
#include "render_input.h"
#include <zlib.h>

// Little-endian GXB1. Directory entries contain the existing XXH3 key,
// offset and byte length. The buffer is read-only once gl_preload returns.
typedef struct { const uint8_t *data; uint32_t count; } ShaderBank;
typedef struct { const uint8_t *data; uint32_t size; } ShaderEntry;

static inline uint32_t shader_word(const uint8_t *p) {
    uint32_t value;
    memcpy(&value,p,4);
    return value;
}

static inline uint64_t shader_key(const uint8_t *p) {
    uint64_t key;
    memcpy(&key,p,8);
    return key;
}

static inline bool shader_open(ShaderBank *bank,const uint8_t *p,size_t bytes) {
    *bank=(ShaderBank){0};
    if (!p || bytes<16 || bytes>512*1024 || memcmp(p,"GXB1",4) ||
        shader_word(p+8)!=bytes) return false;
    unsigned count=shader_word(p+4);
    if (!count || count>1024 || count>(bytes-16)/16 ||
        crc32(0,p+16,bytes-16)!=shader_word(p+12)) return false;
    unsigned offset=16+16*count;
    for (unsigned i=0;i<count;++i) {
        const uint8_t *entry=p+16+i*16;
        uint32_t size=shader_word(entry+12);
        if ((i && shader_key(entry-16)>=shader_key(entry)) ||
            shader_word(entry+8)!=offset || offset>bytes || size>bytes-offset ||
            !valid_gxp(p+offset,size)) return false;
        offset+=(size+3u)&~3u;
    }
    if (offset!=bytes) return false;
    *bank=(ShaderBank){p,count};
    return true;
}

static inline ShaderEntry shader_lookup(const ShaderBank *bank,uint64_t key) {
    unsigned lo=0,hi=bank->count;
    while (lo<hi) {
        unsigned mid=lo+(hi-lo)/2;
        const uint8_t *entry=bank->data+16+16*mid;
        uint64_t found=shader_key(entry);
        if (found==key)
            return (ShaderEntry){bank->data+shader_word(entry+8),shader_word(entry+12)};
        if (found<key) lo=mid+1;
        else hi=mid;
    }
    return (ShaderEntry){0};
}
