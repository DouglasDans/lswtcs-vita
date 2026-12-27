#pragma once
#include <stdio.h>
#include <stdlib.h>
#include "encounters.h"

enum { SPEEDER_OBJECT_BYTES=73805 };

// Shared Xbox/PS3 effect heights and burst radii for kits 09, 07 and 04.
// Leave the Android flags intact. The native loader normalizes bit 7.
static inline bool speeder_minikits(unsigned char *data,size_t size) {
    static const unsigned positions[]={26643,26929,27358,63103,63385,63808};
    if (!data || size!=SPEEDER_OBJECT_BYTES) return false;
    for (unsigned i=0;i<6;++i)
        if (pack_word(data+positions[i])!=0x3f999999u) return false;
    for (unsigned i=0;i<6;++i) {
        float value=i<3?1.0f:0.65f;
        memcpy(data+positions[i],&value,sizeof value);
    }
    return true;
}
