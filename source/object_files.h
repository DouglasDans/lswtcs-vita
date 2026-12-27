#pragma once
#include "route_pack.h"
#include "maul_route.h"
#include "speeder_objects.h"
#include "pickup_layout.h"

// Scene-local records are checked against the original file. The mine
// coordinates use the local v31 stride. Target flags and pickup data are independent.
typedef struct {
    const char *name;
    unsigned offset,bytes,source,result;
    const RouteByte *edits;
    const PickupLayout *pickups;
} ObjectFile;

static const ObjectFile object_files[]={
    // Restore the physical target on prison_stone1. The neighboring
    // prison_blast1 receives its touch override in the level initializer.
    {"jabbaspalace_b.giz",397606400,32326,0xb923a15au,0x8f88d0a3u,
     (const RouteByte[]){{25263,6,5},{0}},NULL},
    {"anewhope_b.giz",177803776,12073,0xffa61cdau,0x2a8bd74au,
     (const RouteByte[]){
        {336,32,144},{337,65,64},{522,32,144},{523,65,64},{708,32,144},
        {709,65,64},{894,32,144},{895,65,64},{1080,32,144},{1081,65,64},
        {1266,32,144},{1267,65,64},{1452,32,144},{1453,65,64},{1638,32,144},
        {1639,65,64},
        {0}},NULL},
    {"pursuit_c.giz",166204928,19732,0x43d7284du,0x1f448c31u,
     (const RouteByte[]){
        {522,149,150},{1636,236,235},{2969,160,32},{3134,160,32},{3299,160,32},
        {3464,160,32},{3647,160,32},{3812,160,32},{3977,160,32},{4142,160,32},
        {4307,160,32},
        {0}},NULL},
    // A New Hope A. Restore nine door records. Keep the local gas props.
    {"anewhope_a.giz",174396160,26837,0xd757d5c1u,0x8b870b5eu,
     (const RouteByte[]){{88,96,32},{134,191,0},{222,64,0},{267,191,0},
                         {355,96,32},{400,191,0},{488,96,32},{533,191,0},
                         {621,96,32},{666,191,0},{754,96,32},{799,191,0},
                         {887,64,0},{932,191,0},{1020,64,0},{1065,191,0},
                         {2637,96,32},{2683,191,0},{0}},NULL},
    {"jedi_b.giz",142270976,21606,0xa3226359u,0x754e0790u,
     (const RouteByte[]){
        {756,160,0},{757,64,0},{870,69,29},{871,240,109},{872,111,112},
        {882,92,29},{883,114,109},{884,32,112},{892,160,0},{893,64,0},
        {920,3,2},{921,2,0},{949,204,254},{950,204,255},{951,204,63},
        {952,62,63},{953,204,254},{954,204,255},{955,204,63},{956,62,63},
        {14745,169,122},{14884,169,122},{15023,169,122},{15162,169,122},{15301,169,122},
                         {15440,169,122},{15579,169,122},{15718,169,122},{15857,169,122},{15996,169,122},
                         {0,0,0}},NULL},
    // Force13 motion flags and scale. Keep the prior detonator target.
    {"dagobah_b.giz",319109632,13385,0x144425ffu,0xb986733au,
     (const RouteByte[]){
        {6233,1,0},{6259,1,0},{6285,1,0},{6311,1,0},{6337,1,0},
        {6363,1,0},{6389,1,0},{6415,1,0},{6441,1,0},{6467,1,0},
        {6493,1,0},{6519,1,0},{6545,1,0},{6597,1,0},{6623,1,0},
        {6675,1,0},{6701,1,0},{6727,1,0},{6753,1,0},{6779,1,0},
        {6831,1,0},{6883,1,0},{6909,1,0},{6935,1,0},{6961,1,0},
        {6987,1,0},{7013,1,0},{7039,1,0},{7065,1,0},{7091,1,0},
        {7117,1,0},{7143,1,0},{7169,1,0},{7195,1,0},{7221,1,0},
        {7246,1,0},{7271,1,0},{7296,1,0},{7321,1,0},{7346,1,0},
        {7371,1,0},{7421,1,0},{7473,1,0},{7491,153,0},{7492,153,0},
        {7493,89,128},{10724,6,5},
        {0}},NULL},
    // Flags on the four chair pairs in Force6 through Force9.
    {"hothescape_a.giz",346131712,20701,0xd2ff80ceu,0x466c57c6u,
     (const RouteByte[]){
        {5694,4,0},{5845,4,0},{5996,4,0},{6147,4,0},
        {0}},NULL},
    {"hothescape_b.giz",348573952,18614,0x872a83c4u,0x077932beu,
     (const RouteByte[]){{14630,6,4},{0,0,0}},NULL},
    {"speederchase_a.giz",419320320,SPEEDER_OBJECT_BYTES,0xb839226bu,0xbd8e8685u,NULL,NULL},
    {"new_town.giz",13591296,76718,0x26d57e9au,0x2baa6e83u,
     NULL,
     &(const PickupLayout){70104,236,236,69,new_town_coordinates}},
    {"kashyyyk_d.giz",209782016,17404,0xdaeaf75bu,0xf6d50a12u,
     NULL,
     &(const PickupLayout){15215,71,71,1,kashyyyk_d_coordinates}},
    {"deathstarrescue_b.giz",261249792,22008,0x50feea96u,0xb2cbdd47u,
     (const RouteByte[]){{11030,17,16},{11179,17,16},{11626,17,16},{11775,17,16},{20484,9,10},{0}},
     &(const PickupLayout){16162,182,179,2,deathstarrescue_b_coordinates}},
    {"map.giz",424181248,75607,0x07205a39u,0xd07392f4u,
     (const RouteByte[]){{13608,230,115},{13609,64,249},{13610,77,25},{0}},
     &(const PickupLayout){73454,55,28,0,NULL}},
};
enum { OBJECT_FILE_COUNT=sizeof object_files/sizeof object_files[0] };

static inline const ObjectFile *object_file(const char *name) {
    for (unsigned i=0;i<OBJECT_FILE_COUNT;i++)
        if (maul_name(name,object_files[i].name)) return object_files+i;
    return NULL;
}

static inline unsigned object_bytes(const ObjectFile *profile) {
    const PickupLayout *p=profile->pickups;
    return profile->bytes-(p?23u*(p->original-p->keep):0u);
}

static inline unsigned char *read_objects(const ObjectFile *profile,const char *path) {
    if (!profile || !path) return NULL;
    FILE *f=fopen(path,"rb");
    if (!f) return NULL;
    unsigned n=profile->bytes;
    unsigned char *data=malloc(n);
    bool ok=data && !fseek(f,profile->offset,SEEK_SET) && fread(data,1,n,f)==n &&
        script_signature((char *)data,n)==profile->source;
    fclose(f);
    if (ok && !profile->edits && !profile->pickups) ok=speeder_minikits(data,n);
    for (const RouteByte *p=profile->edits;ok && p && p->at;p++) {
        ok=p->at<n && data[p->at]==p->before;
        if (ok) data[p->at]=p->after;
    }
    if (ok && profile->pickups) ok=apply_pickups(profile->pickups,data,n);
    if (ok && script_signature((char *)data,object_bytes(profile))==profile->result) return data;
    free(data);
    return NULL;
}
