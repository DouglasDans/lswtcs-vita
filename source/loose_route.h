#pragma once
#include "route_pack.h"
#include <stdio.h>

// Grievous A stores its AI2 separately in Levels.dat. EdFileOpen asks
// for the map in the package first, then tries the loose file. Supply both
// corrected entries together or leave the original fallback intact.
enum { GRIEVOUS_SOURCE=14443, GRIEVOUS_GRAPH=14488, GRIEVOUS_SIZE=GRIEVOUS_GRAPH+18992 };

static inline bool grievous_source(const unsigned char *pack,size_t available) {
    return pack && available>=GRIEVOUS_SOURCE && pack_word(pack)==0x1234567a &&
        pack_word(pack+4)==7 && pack_word(pack+8)==GRIEVOUS_SOURCE &&
        script_signature((const char *)pack+24,GRIEVOUS_SOURCE-24)==0xe21a0610u;
}

static inline void route_word(unsigned char *at,uint32_t value) {
    memcpy(at,&value,sizeof value);
}

static inline bool grievous_build(unsigned char *out,const unsigned char *pack,
                                  unsigned char *graph) {
    static const RouteProfile layout={
        .matrix=7003,.nodes=100,.unnamed=16,.target_graph=18992,
        .group_cuts={17520,17858},.refs={18496,18919}
    };
    if (script_signature((char *)graph,19607)!=0x890ff3cdu) return false;
    // Restore the two shared, directional jump flags on the original edges.
    graph[28+25*22+6]=0;
    graph[28+27*22+2]=0;
    if (!project_route(&layout,graph,19607,out+GRIEVOUS_GRAPH) ||
        script_signature((char *)out+GRIEVOUS_GRAPH,18992)!=0x4bad1e03u) return false;

    // Preserve all seven original item IDs. Reserve one more directory
    // entry and 16 bytes for its name, keeping existing alignment.
    memcpy(out,pack,220);
    route_word(out+4,8);
    route_word(out+8,GRIEVOUS_SIZE);
    memcpy(out+264,pack+220,GRIEVOUS_SOURCE-220);
    for (unsigned i=0;i<7;++i) {
        unsigned char *entry=out+24+i*28;
        route_word(entry,pack_word(entry)+44);
        route_word(entry+4,pack_word(entry+4)+44);
    }
    memset(out+220,0,44);
    route_word(out+220,248);
    route_word(out+224,GRIEVOUS_GRAPH);
    route_word(out+228,18992);
    route_word(out+232,1);
    memcpy(out+248,"GRIEVOUS_A.AI2",sizeof "GRIEVOUS_A.AI2");
    unsigned char *script=out+13927+44;
    memcpy(script+291,script+473,41);
    route_word(out+24+6*28+8,332);
    return script_signature((char *)script,332)==0x761fb38du &&
           script_signature((char *)out+24,GRIEVOUS_SIZE-24)==0xd8062f51u;
}

static inline unsigned char *grievous_pack(const unsigned char *pack,size_t available,
                                            const char *levels) {
    static _Alignas(16) unsigned char out[GRIEVOUS_SIZE];
    static atomic_uint status;
    if (!grievous_source(pack,available) || !levels) return NULL;
    unsigned state=0;
    if (atomic_compare_exchange_strong(&status,&state,1)) {
        unsigned char *data=malloc(19607);
        FILE *f=data?fopen(levels,"rb"):NULL;
        bool read=f && fseek(f,200850944,SEEK_SET)==0 && fread(data,1,19607,f)==19607;
        if (f) fclose(f);
        state=read && grievous_build(out,pack,data)?2:0;
        free(data);
        atomic_store(&status,state);
    }
    return state==2?out:NULL;
}
