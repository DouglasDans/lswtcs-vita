#pragma once
#include "encounters.h"

// Edge 42 and the two last edges belong to the Android-only side branch.
static inline bool rescue_edge(unsigned char *p) {
    if (p[1] || p[0]==42 || p[0]>=85) return false;
    if (p[0]>42) --p[0];
    return true;
}

static inline bool rescue_graph(unsigned char *g) {
    // AI2 v20: 28-byte header, 87 edges of 22 bytes, variable-size nodes,
    // then one byte per source/destination pair. Keep the local coordinates.
    unsigned pos=28+87*22;
    for (unsigned i=0; i<77; ++i) {
        if (pos>5420-40) return false;
        unsigned name=pack_word(g+pos);
        if (name>5420-pos-40) return false;
        unsigned char *node=g+pos+4+name;
        unsigned count=node[24];
        unsigned bytes=40+name+2*(count+(count&1));
        if (node[31] || bytes>5420-pos) return false;
        if (i==26) {
            if (count!=3 || node[36]!=42 || node[37]) return false;
            node[24]=2;
        }
        for (unsigned n=0;n<node[24];++n)
            if (!rescue_edge(node+32+2*n)) return false;
        pos+=bytes;
    }
    if (pos!=5420) return false;
    // Creature records also store a path and an edge number. Only these
    // eight bindings move. Preserve the device-specific character flags.
    static const uint16_t refs[]={2202,2367,2697,3554,3735,4081,4262,4443};
    for (unsigned i=0;i<sizeof refs/sizeof refs[0];++i)
        if (!rescue_edge(g+12030+refs[i])) return false;
    g[24]=77;
    g[26]=84;
    memmove(g+952,g+974,1898-974);
    memmove(g+1876,g+1942,3184-1942);
    memmove(g+3118,g+3188,5420-3188);
    for (unsigned row=0;row<77;++row)
        memmove(g+5350+row*77,g+5630+row*80,77);
    memmove(g+11279,g+12030,17395-12030);
    return script_signature((char *)g,16644)==0x31d1bf58u;
}

// NuFilePakLoad has already checked the pack. Update both entries in a
// temporary copy before EdFileOpen or the script parser can borrow either.
static inline bool rescue_path(unsigned char *pack,size_t available) {
    enum { SIZE=21554, HEADER=24, SCRIPT=3848, GRAPH=4157 };
    if (!pack || available<SIZE || pack_word(pack)!=0x1234567a ||
        pack_word(pack+4)!=9 || pack_word(pack+8)!=SIZE ||
        script_signature((char *)pack+HEADER,SIZE-HEADER)!=0x491cb304u) return false;
    unsigned char *copy=malloc(SIZE);
    if (!copy) return false;
    memcpy(copy,pack,SIZE);
    uint32_t script_size=127, graph_size=16644;
    memcpy(copy+HEADER+7*28+8,&script_size,4);
    memcpy(copy+HEADER+8*28+8,&graph_size,4);
    // Drop the two PLAT1 controls together. Leave ZIP1 intact.
    memcpy(copy+SCRIPT+120,copy+SCRIPT+300,7);
    bool ok=rescue_graph(copy+GRAPH) &&
        script_signature((char *)copy+HEADER,SIZE-HEADER)==0xaeee2898u;
    if (ok) memcpy(pack+HEADER,copy+HEADER,SIZE-HEADER);
    free(copy);
    return ok;
}
