#pragma once
#include "maul_route.h"

// Death Star Escape B. The original flow box 3 drives a platform obstacle.
// Both consoles use the existing GAP animation for this same box instead.
// Keep every saved box index, changing the target and the six AI windows
// together. The larger level script is the last item in its package.
enum { BRIDGE_ORIGINAL=22467, BRIDGE_PACK=23040, BRIDGE_GIZ=13373, BRIDGE_FLOW=14379 };
typedef struct {
    _Alignas(16) unsigned char pack[BRIDGE_PACK];
    unsigned char giz[13504];
    char flow[14391];
} BridgeData;

static inline bool bridge_configure(BridgeData *d) {
    if (script_signature((char *)d->pack,BRIDGE_ORIGINAL)!=0x5974c9bdu ||
        script_signature((char *)d->giz,sizeof d->giz)!=0xd7a25edeu ||
        script_signature(d->flow,sizeof d->flow)!=0xac0c4779u) return false;

    // Remove only the trailing PLATFORM obstacle. Adjust the section size,
    // object count and panel value to the shared console record.
    memmove(d->giz+1827,d->giz+1958,sizeof d->giz-1958);
    d->giz[19]=12;
    d->giz[24]=12;
    d->giz[13048]=79;
    static const char target[]="gap_1\"\r\n\tNum_Gizmos 1\r\n\tGizmo {\r\n"
                               "\t\tType \"NuSpecial\"\r\n\t\tName \"gap";
    _Static_assert(sizeof target-1==64,"GAP flow target");
    memcpy(d->flow+1968,target,sizeof target-1);
    memmove(d->flow+2032,d->flow+2044,sizeof d->flow-2044);

    // Retain the local syntax for off_flag and the space between parameters.
#define GAP_EDGE(a,b,flags,frames) "CnxController \"from=" a "\" \"to=" b "\" " flags \
    " \"obj=gap\" \"checkvisible\" \"on_frames=" frames "\""
#define GAP_JUMP "\"off_flag=DONT_JUMP_NOW\" \"on_flag=JUMP_NOW\""
#define GAP_WAIT "\"off_flag=BLOCK\""
    static const char gates[]=
        GAP_EDGE("moving_l","moving_c_l",GAP_JUMP,"45TO60") "\r\n"
        GAP_EDGE("premove_l","moving_l",GAP_WAIT,"45TO60") "\r\n"
        GAP_EDGE("moving_c_r","moving_r",GAP_JUMP,"60TOlastframe") "\r\n"
        GAP_EDGE("moving_r","moving_c_r",GAP_JUMP,"60TO90") "\r\n"
        GAP_EDGE("premove_r","moving_r",GAP_WAIT,"60TO90") "\r\n"
        GAP_EDGE("moving_c_l","moving_l",GAP_JUMP,"1TOlastframe");
#undef GAP_WAIT
#undef GAP_JUMP
#undef GAP_EDGE
    _Static_assert(sizeof gates-1==765,"GAP script size");
    unsigned char *script=d->pack+17850;
    memmove(script+612+sizeof gates-1,script+804,BRIDGE_ORIGINAL-17850-804);
    memcpy(script+612,gates,sizeof gates-1);
    uint32_t bytes=BRIDGE_PACK, length=5188;
    memcpy(d->pack+8,&bytes,4);
    memcpy(d->pack+24+4*28+8,&length,4);
    return script_signature((char *)d->pack,BRIDGE_PACK)==0x1c69f095u &&
        script_signature((char *)d->giz,BRIDGE_GIZ)==0xc6b20335u &&
        script_signature(d->flow,BRIDGE_FLOW)==0x1b997fdcu;
}

static inline bool bridge_prepare(BridgeData *d,const char *levels) {
    FILE *f=fopen(levels,"rb");
    if (!f) return false;
    unsigned char *block=malloc(6510);
    bool ok=block && !fseek(f,255355392,SEEK_SET) && fread(block,1,6510,f)==6510 &&
        scene_unpack(d->pack,BRIDGE_ORIGINAL,block,6510) &&
        !fseek(f,255384576,SEEK_SET) && fread(d->flow,1,sizeof d->flow,f)==sizeof d->flow &&
        !fseek(f,255399168,SEEK_SET) && fread(d->giz,1,sizeof d->giz,f)==sizeof d->giz;
    free(block);
    fclose(f);
    return ok && bridge_configure(d);
}

static inline unsigned char *bridge_pack(MaulSession *s,BridgeData *d,
                                         const unsigned char *pack,size_t available) {
    if (!s->flow || s->applied || !pack || available<BRIDGE_ORIGINAL ||
        pack_word(pack)!=0x1234567a || pack_word(pack+4)!=5 || pack_word(pack+8)!=BRIDGE_ORIGINAL ||
        script_signature((char *)pack+24,BRIDGE_ORIGINAL-24)!=0x7d696b8bu) return NULL;
    s->applied=true;
    return d->pack;
}
