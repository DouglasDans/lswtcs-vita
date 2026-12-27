#pragma once
#include <stdio.h>
#include <zlib.h>
#include "route_pack.h"

// The two floor switches are in a different file from WAIT1. Build and
// validate both results before changing the first EdFileOpen buffer.
typedef struct {
    unsigned char pack[7468];
    bool ready;
} VaderRoute;

static inline bool vader_inflate(VaderRoute *state,unsigned char *data) {
    if (script_signature((char *)data,2458)!=0x1bdce379u) return false;
    // This DFLT entry carries a single raw DEFLATE block.
    data[12]|=4;
    z_stream stream={0};
    stream.next_in=data+12;
    stream.avail_in=2446;
    stream.next_out=state->pack;
    stream.avail_out=sizeof state->pack;
    if (inflateInit2(&stream,-15)!=Z_OK) return false;
    bool ok=inflate(&stream,Z_FINISH)==Z_STREAM_END && stream.total_out==sizeof state->pack;
    inflateEnd(&stream);
    return ok && route_pack(state->pack,sizeof state->pack);
}

static inline bool vader_prepare(VaderRoute *state,unsigned char *block,const char *levels) {
    static const RouteByte pads[]={
        {320,228,123},{321,230,207},{336,142,212},{337,18,38},{338,17,191},
        {339,62,61},{354,16,0},{459,22,73},{460,223,215},{467,106,207},
        {468,101,85},{475,208,209},{476,151,158},{477,15,174},{478,62,61},{493,16,0}
    };
    state->ready=false;
    if (!block || script_signature((char *)block,4096)!=0xa86f5a07u) return false;
    unsigned char *scratch=malloc(6681);
    FILE *f=scratch?fopen(levels,"rb"):NULL;
    bool ok=f && !fseek(f,222633984,SEEK_SET) && fread(scratch,1,2458,f)==2458 &&
        vader_inflate(state,scratch) && !fseek(f,222673664,SEEK_SET) &&
        fread(scratch,1,6681,f)==6681 && !memcmp(scratch,block,4096) &&
        script_signature((char *)scratch,6681)==0x23bfbb8eu;
    if (f) fclose(f);
    if (ok) {
        for (unsigned i=0;i<sizeof pads/sizeof pads[0];++i) {
            RouteByte e=pads[i];
            if (scratch[e.at]!=e.before) { ok=false; break; }
            scratch[e.at]=e.after;
        }
        if (ok && script_signature((char *)scratch,6681)==0xfef31fa1u) {
            memcpy(block,scratch,4096);
            state->ready=true;
        }
    }
    free(scratch);
    return state->ready;
}

static inline bool vader_apply(const VaderRoute *state,unsigned char *pack,size_t available) {
    if (!state->ready || !pack || available<sizeof state->pack ||
        pack_word(pack)!=0x1234567a || pack_word(pack+4)!=5 ||
        pack_word(pack+8)!=sizeof state->pack ||
        script_signature((char *)pack+24,sizeof state->pack-24)!=0xe393dcb8u) return false;
    memcpy(pack+24,state->pack+24,sizeof state->pack-24);
    return true;
}
