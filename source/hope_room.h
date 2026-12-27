#pragma once
#include "encounters.h"

// A New Hope A. Keep the native v20 actor layout, including its extra
// spawn-set byte. Console v14 has no named ACTIVATE area per actor.
static inline bool hope_actor(unsigned char *out,const unsigned char *src,
                              unsigned size,bool first) {
    if ((size!=181 && size!=213) || src[size-49]!=1 || (src[93]&~32u)) return false;
    unsigned prefix=size-36;
    memcpy(out,src,prefix);
    out[prefix-13]=0;
    out[93]=0;
    if (first) out[98]=1;
    static const float ranges[]={6.f,3.f,.5f,-.5f};
    memcpy(out+prefix,ranges,sizeof ranges);
    memset(out+prefix+sizeof ranges,0,4);
    return true;
}

static inline bool hope_room(unsigned char *pack,size_t available) {
    enum { bytes=13423, graph=1907, original=8890, projected=8362, manifest=13383 };
    if (!pack || available<bytes || pack_word(pack)!=0x1234567a ||
        pack_word(pack+4)!=8 || pack_word(pack+8)!=bytes ||
        script_signature((char *)pack+24,bytes-24)!=0xec68e17bu) return false;
    const unsigned char *src=pack+graph;
    unsigned char *copy=malloc(bytes);
    if (!copy) return false;
    memcpy(copy,pack,bytes);
    unsigned char *out=copy+graph;
    uint32_t count=4;
    memcpy(out+4098,&count,4);
    // Keep C3PO_ROOM, CUTSCENE, STORM1/2 and both independent locators.
    memcpy(out+4278,src+4454,104);
    unsigned read=4558,write=4382;
    bool ok=true;
    for (unsigned i=0;i<22;i++) {
        unsigned size=(i>=2 && i<6)?213:181;
        if (!hope_actor(out+write,src+read,size,!i)) { ok=false; break; }
        read+=size;
        write+=size-16;
    }
    if (ok && read==8668 && write+original-read==projected) {
        // The Android gas markers bind to the local scene's meshes.
        memcpy(out+write,src+read,original-read);
        static const char scripts[]="C3PO\r\nLevel\r\nR2andLeia";
        uint32_t length=projected;
        memcpy(copy+32+2*28,&length,4);
        length=sizeof scripts-1;
        memcpy(copy+32+7*28,&length,4);
        memcpy(copy+manifest,scripts,length);
        ok=script_signature((char *)copy+24,bytes-24)==0x68109e2du;
        if (ok) memcpy(pack+24,copy+24,bytes-24);
    } else ok=false;
    free(copy);
    return ok;
}
