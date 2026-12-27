#pragma once
#include "scene_extensions.h"

// Only publish the collision/Force data if the matching route and all
// its script entries have already passed the complete package checks.
typedef struct {
    const char *name;
    unsigned offset, compressed, bytes, source;
    unsigned giz_offset, giz_bytes, giz_source, giz_result;
    const RouteByte *edits;
    const SceneExtension *extension;
} SceneRoute;

static const SceneRoute scene_routes[]={
    {"rescue_c.giz",66608384,12959,54085,0x746baf59u,
     66684160,27790,0x874b9a69u,0x4d148bdbu,NULL,&palace_lifts},
    {"temple_c.giz",217662464,7233,26028,0x8080cb17u,
     217707776,21500,0x86824c99u,0x0376fa23u,NULL,&temple_files},
    {"emperorfight_a.giz",377481984,12874,50923,0xc2e08646u,
     377593344,52342,0x6c120558u,0xcc88223du,
     (const RouteByte[]){
        {5084,112,104},{5236,247,230},{5237,59,232},{5238,228,33},{5240,53,34},
        {5241,65,166},{5242,148,4},{5244,95,223},{5245,36,248},{5246,79,75},
        {5252,172,171},{5264,114,230},{5265,249,173},{5266,78,55},{5451,108,107},
        {5461,64,240},{5462,65,64},{5463,39,230},{5464,227,173},{5465,72,55},
        {5711,108,107},{5721,64,240},{5722,65,64},{5955,131,230},{5956,163,232},
        {5957,172,33},{5959,229,49},{5960,68,177},{5961,187,121},{5962,62,61},
        {5963,130,238},{5964,86,148},{5971,108,107},{5983,77,230},{5984,11,173},
        {5985,81,55},{6228,108,107},{6238,64,240},{6239,65,64},{6240,108,230},
        {6241,229,173},{6242,74,55},{6484,108,107},{6494,64,240},{6495,65,64},
        {6496,108,230},{6497,229,173},{6498,74,55},{6725,190,250},{6726,188,39},
        {6727,168,24},{6733,27,7},{6734,13,119},{6735,53,56},{6741,108,107},
        {6753,108,230},{6754,229,173},{6755,74,55},{6998,108,107},{7008,64,240},
        {7009,65,64},{7010,114,230},{7011,249,173},{7012,78,55},{7255,108,107},
        {7265,64,240},{7266,65,64},{7267,39,230},{7268,227,173},{7269,72,55},
        {7499,129,131},{7500,91,245},{7501,223,31},{7503,229,49},{7504,68,177},
        {7505,187,249},{7506,62,61},{7507,96,61},{7508,200,150},{7509,53,56},
        {7515,108,107},{7527,214,230},{7528,236,173},{7529,76,55},{7714,108,107},
        {7724,64,240},{7725,65,64},{7726,77,230},{7727,11,173},{7728,81,55},
        {7971,108,107},{7981,64,240},{7982,65,64},{7983,141,230},{7984,233,173},
        {7985,78,55},{11592,229,148},{11593,68,72},{11594,187,98},{11595,61,190},
        {11614,64,240},{11615,65,64},{11616,157,92},{11617,210,173},{11618,76,46},
        {11854,229,112},{11855,68,90},{11856,187,144},{11857,61,190},{11876,64,240},
        {11877,65,64},{11878,124,196},{11879,196,29},{11880,78,38},{12124,230,131},
        {12125,232,245},{12126,33,31},{12132,61,101},{12133,150,25},{12138,64,240},
        {12139,65,64},{12140,123,129},{12141,165,207},{12142,72,34},{12378,229,248},
        {12379,68,223},{12380,187,74},{12381,60,190},{12400,64,240},{12401,65,64},
        {12402,159,222},{12403,234,136},{12404,74,57},{39203,6,5},{39350,6,5},
        {39497,6,5},{40951,6,5},{41096,6,5},{46229,134,133},{46368,134,133},
        {0}
     },&emperor_files},
    {"nb_kashyyyk_a.giz",437757952,4281,10209,0x720cb3efu,
     437773824,13569,0xf2340e09u,0x0be82b04u,NULL,&bonus_bridge_files},
    {"negotiations_c.giz",46961152,10238,30193,0x1085e9cfu,
     47011840,14846,0x6d896ecbu,0xc1053e2du,
     (const RouteByte[]){{4647,1,0},{5918,1,0},{0}},NULL},
    {"retake_g.giz",112286720,14328,66790,0xe93c004bu,
     112369664,14076,0xb394fff0u,0xf2d46c76u,
     (const RouteByte[]){{2465,3,0},{7399,3,0},{10254,6,5},{10393,6,5},{0}},NULL},
    {"endorbattle_c.giz",388544512,9953,31032,0x7d2fbabau,
     388603136,28239,0xde5b78cau,0xdfd0b21bu,
     (const RouteByte[]){
        {8687,32,192},{8688,65,63},{8891,32,0},{8892,65,0},{13885,132,4},
        {14034,132,4},{14183,132,4},{14332,132,4},{14481,132,4},{14630,132,4},
        {14779,132,4},{14928,132,4},{15077,132,4},{15227,132,4},{15377,132,4},
        {15527,132,4},{15677,132,4},{15827,132,4},{15977,132,4},{16127,132,4},
        {16277,132,4},{16427,132,4},{16577,132,4},
        {0}},NULL},
    {"deathstarescape_c.giz",256706816,12468,47187,0xcc874706u,
     256793856,20579,0x3bfd31afu,0x5b376df5u,
     (const RouteByte[]){{19,199,101},{20,21,19},{24,32,29},{0}},&hangar_files},
    {"vader_c.giz",224344576,5019,11856,0x47290b76u,
     224366336,10839,0xa0096ed4u,0xa0096ed4u,NULL,&tower_files},
    {"sarlaccpit_a.giz",411287552,12432,44320,0x1f61c46au,
     411373312,46636,0x9c975703u,0x2a068c23u,
     (const RouteByte[]){
        {3981,68,44},{3982,37,39},{3986,54,58},{5278,0,154},{5279,0,153},
        {5280,0,57},{5281,0,64},{5522,103,154},{5523,102,153},{5524,38,25},{0}
     },&pit_files},
    // These object files have no paired AI edit. The original scripts
    // and the independent encounter patches still use their usual paths.
    {.name="lego_city.giz",.giz_offset=16112384,.giz_bytes=72785,
     .giz_source=0x61f2e33fu,.giz_result=0x714c2792u,.extension=&city_files,
     .edits=(const RouteByte[]){
        {72248,32,0},{72664,26,0},{72665,65,0},{72666,254,0},{72667,62,0},
        {72668,64,0},{72669,127,0},{72670,227,0},{72672,212,205},{72673,139,204},
        {72674,161,204},{72675,62,61},{72686,128,192},{72687,65,64},{72696,108,102},
        {72697,223,102},{72698,184,166},{72700,108,0},{72701,45,0},{72702,151,0},
        {72703,64,0},{72704,113,0},{72705,137,0},{72706,56,64},{72707,62,63},
        {72712,0,1},{0}}},
    {.name="dagobah_e.giz",.giz_offset=325974784,.giz_bytes=27296,
     .giz_source=0x0a934f25u,.giz_result=0xd02eb40fu,.extension=&swamp_files,
     .edits=(const RouteByte[]){{24539,7,5},{24695,7,5},{27152,188,7},
                               {27153,102,11},{27154,219,50},{0}}},
    {.name="moseisley_a.giz",.giz_offset=270940928,.giz_bytes=33884,
     .giz_source=0x728bd47bu,.giz_result=0x4b94065bu,.extension=&mos_files},
    {.name="jabbaspalace_a.giz",.giz_offset=395132928,.giz_bytes=19423,
     .giz_source=0xc5e294dcu,.giz_result=0x7038ba43u,.extension=&jabba_files}
};
enum { SCENE_COUNT=sizeof scene_routes/sizeof scene_routes[0] };

static inline const SceneRoute *scene_by_name(const char *path) {
    for (unsigned i=0;i<SCENE_COUNT;++i)
        if (maul_name(path,scene_routes[i].name)) return &scene_routes[i];
    return NULL;
}

static inline const SceneRoute *scene_by_size(unsigned bytes) {
    if (!bytes) return NULL;
    for (unsigned i=0;i<SCENE_COUNT;++i)
        if (bytes==scene_routes[i].bytes) return &scene_routes[i];
    return NULL;
}

static inline unsigned char *scene_prepare(const SceneRoute *r,const char *path) {
    if (!path || !r) return NULL;
    FILE *f=fopen(path,"rb");
    if (!f) return NULL;
    const SceneExtension *e=r->extension;
    unsigned output=e?e->giz_size:r->giz_bytes;
    unsigned capacity=output>r->giz_bytes?output:r->giz_bytes;
    unsigned char *data=malloc(r->bytes+capacity+(e?e->flow_size:0));
    unsigned char *giz=data?data+r->bytes:NULL;
    bool ok=data!=NULL;
    if (ok && r->bytes) {
        unsigned char *block=malloc(r->compressed);
        ok=block && !fseek(f,r->offset,SEEK_SET) &&
            fread(block,1,r->compressed,f)==r->compressed &&
            scene_unpack(data,r->bytes,block,r->compressed) &&
            script_signature((char *)data,r->bytes)==r->source && route_pack(data,r->bytes);
        free(block);
    }
    ok=ok && !fseek(f,r->giz_offset,SEEK_SET) && fread(giz,1,r->giz_bytes,f)==r->giz_bytes &&
        script_signature((char *)giz,r->giz_bytes)==r->giz_source;
    if (ok && e && e->adjust) ok=e->adjust(giz);
    if (ok && e && e->flow) ok=read_scene_flow(f,e,(char *)giz+output);
    fclose(f);
    for (const RouteByte *c=r->edits;ok && c && c->at;++c) {
        ok=c->at<output && giz[c->at]==c->before;
        if (ok) giz[c->at]=c->after;
    }
    if (ok && script_signature((char *)giz,output)==r->giz_result) return data;
    free(data);
    return NULL;
}

static inline bool scene_apply(const SceneRoute *pending,const SceneRoute *match,
                               const unsigned char *data,unsigned char *pack,size_t available) {
    if (!match || !match->bytes || pending!=match || !data || !pack || available<match->bytes ||
        pack_word(pack)!=0x1234567a || pack_word(pack+4)!=pack_word(data+4) ||
        pack_word(pack+8)!=match->bytes) return false;
    for (unsigned i=0;i<sizeof routes/sizeof routes[0];++i) {
        if (routes[i].size!=match->bytes ||
            script_signature((char *)pack+24,match->bytes-24)!=routes[i].source) continue;
        memcpy(pack+24,data+24,match->bytes-24);
        return true;
    }
    return false;
}
