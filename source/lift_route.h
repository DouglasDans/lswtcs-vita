#pragma once
#include "maul_route.h"

// Emperor B uses one complete 128-frame lift cycle. Keep all 79 Android
// progress indices. Four former timer/loop boxes have no targets or links.
enum { LIFT_GIZ=16629, LIFT_FLOW=15080 };
typedef struct {
    unsigned char pack[6735], giz[16766];
    char flow[LIFT_FLOW];
} LiftData;

#define IDLE_LIFT_BOX(id) "FlowBox {\r\n\tBoxID " #id "\r\n\tx 0\r\n\ty 0\r\n" \
    "\tName \"Unused " #id "\"\r\n\tCondition {\r\n\t\tType Any\r\n\t}\r\n}\r\n\r\n"

static inline bool lift_flow(char *dest,const char *src) {
    static const ScriptEdit edits[]={
        {7575,187,"FlowBox {\r\n\tBoxID 35\r\n\tParent 31 0\r\n\tx -200.000000\r\n"
                  "\ty -1300.000000\r\n\tName \"obstacle6_1\"\r\n\tNum_Gizmos 1\r\n"
                  "\tGizmo {\r\n\t\tType \"GizObstacle\"\r\n\t\tName \"obstacle6\"\r\n\t}\r\n}\r\n\r\n"},
        {11174,177,IDLE_LIFT_BOX(54)}, {11920,190,IDLE_LIFT_BOX(58)},
        {12110,190,IDLE_LIFT_BOX(59)}, {13774,145,IDLE_LIFT_BOX(69)}
    };
    return script_signature(src,15451)==0x6fdb3d8du &&
        expand_into(dest,LIFT_FLOW,src,15451,edits,5) &&
        script_signature(dest,LIFT_FLOW)==0x35a51081u;
}
#undef IDLE_LIFT_BOX

// Offsets refer to the compacted obstacle section. Restore the physical
// targeting bit and clear the touch rocket bit, leaving other masks alone.
static inline bool lift_targets(unsigned char *giz,size_t bytes) {
    static const uint16_t at[]={11505,11652,12083,12232,13104,13239,13374,13509};
    if (!giz || bytes!=LIFT_GIZ) return false;
    for (unsigned i=0;i<sizeof at/sizeof at[0];i++)
        if (giz[at[i]]!=6) return false;
    for (unsigned i=0;i<sizeof at/sizeof at[0];i++) giz[at[i]]=5;
    return true;
}

static inline bool lift_prepare(LiftData *d,const char *levels) {
    FILE *f=fopen(levels,"rb");
    if (!f) return false;
    unsigned char *buf=malloc(15451);
    bool ok=buf && !fseek(f,379948288,SEEK_SET) && fread(buf,1,2918,f)==2918 &&
        scene_unpack(d->pack,sizeof d->pack,buf,2918) &&
        script_signature((char *)d->pack,sizeof d->pack)==0x6e61304du &&
        route_pack(d->pack,sizeof d->pack) &&
        !fseek(f,379958784,SEEK_SET) && fread(buf,1,15451,f)==15451 &&
        lift_flow(d->flow,(char *)buf) &&
        !fseek(f,379974400,SEEK_SET) && fread(d->giz,1,sizeof d->giz,f)==sizeof d->giz &&
        script_signature((char *)d->giz,sizeof d->giz)==0xe94b2385u;
    free(buf);
    fclose(f);
    if (!ok) return false;
    unsigned char *g=d->giz;
    memmove(g+2244,g+2381,sizeof d->giz-2381);
    g[19]=173; g[20]=8; g[24]=11;
    memcpy(g+1316,"obstacle6",10);
    g[1386]=2;
    const float last=128.f;
    memcpy(g+1406,&last,sizeof last);
    if (!lift_targets(g,LIFT_GIZ)) return false;
    g[58]=206; // obstacle1 endpoint, shared by both console scenes
    return script_signature((char *)g,LIFT_GIZ)==0xbe755040u;
}

static inline bool lift_apply(MaulSession *s,const LiftData *d,unsigned char *pack,size_t size) {
    if (!s->flow || s->applied || !pack || size<sizeof d->pack ||
        pack_word(pack)!=0x1234567a || pack_word(pack+4)!=4 || pack_word(pack+8)!=sizeof d->pack ||
        script_signature((char *)pack+24,sizeof d->pack-24)!=0x4b6520edu) return false;
    memcpy(pack+24,d->pack+24,sizeof d->pack-24);
    s->applied=true;
    return true;
}
