#pragma once
#include "encounters.h"

enum { RESCUE_TERRAIN_SIZE=502372, KAMINO_TERRAIN_SIZE=185036 };

// Kamino A rows 59 and 60. Both console files use narrow strips at the
// original height. Recompute both the XZ group bounds and the face bounds.
static inline void kamino_surface(unsigned char *group, unsigned index) {
    static const float points[2][8]={
        {-1.32168674f,-1.0714345f,1.64527321f,0.433480263f,
         -1.76652813f,-0.194425106f,1.20043182f,1.31049013f},
        {-1.68819237f,0.211744308f,1.45195389f,-0.886937141f,
         -1.36343098f,1.13994646f,1.77671528f,0.0412650108f}
    };
    const float *p=points[index];
    float bounds[]={p[0],p[0],p[1],p[1]};
    for (unsigned i=0;i<4;++i) {
        float x=p[2*i],z=p[2*i+1];
        if (x<bounds[0]) bounds[0]=x;
        if (x>bounds[1]) bounds[1]=x;
        if (z<bounds[2]) bounds[2]=z;
        if (z>bounds[3]) bounds[3]=z;
        memcpy(group+44+12*i,&x,4);
        memcpy(group+52+12*i,&z,4);
    }
    memcpy(group+4,bounds,16);
    memcpy(group+20,bounds,8);
    memcpy(group+36,bounds+2,8);
    if (!index) group[107]=0x80; // negative zero in the first normal
}

// Palace Rescue C row 53. Rejoin steps split at z=-12.513 on Android.
// Nonnegative entries select a 32-bit word from the local 3,184-byte mesh.
// Negative entries select the new group sizes, bounds and normals.
static inline bool rescue_steps(const unsigned char *input, unsigned char *output) {
    static const int16_t source[]={
        -1,1,2,3,4,5,2,7,8,9,10,2,12,13,14,7,
        10,17,18,9,5,8,22,23,24,25,26,24,28,154,5,14,
        32,8,22,35,36,32,38,5,40,35,14,7,10,5,8,22,
        48,49,50,51,52,53,544,17,2,57,18,9,60,2,62,60,
        2,12,13,17,57,69,17,18,9,73,74,75,76,77,75,544,
        17,2,57,133,3,60,139,133,141,145,133,3,17,57,69,2,
        62,60,-2,229,-3,-4,24,-5,154,1,106,107,40,38,4,36,
        32,38,106,107,4,5,40,35,1,107,35,123,124,24,126,127,
        24,544,154,156,139,158,69,17,139,57,133,158,69,17,57,69,
        160,162,171,139,133,141,172,133,158,-6,229,-7,178,24,180,154,
        156,172,187,133,158,171,160,162,171,156,195,196,172,133,158,200,
        187,202,203,24,205,206,207,208,154,-1,236,546,574,4,240,5,
        107,40,244,35,1,107,35,240,250,35,5,40,35,255,40,244,
        175,175,24,261,262,24,544,236,1,317,250,35,35,236,317,35,
        236,303,35,1,107,35,240,250,35,175,175,24,175,175,24,544,
        390,546,573,548,574,22,585,573,574,546,548,549,390,403,22,405,
        406,9,-8,483,-9,-10,24,-11,154,545,546,467,548,549,69,545,
        552,553,405,467,69,546,548,549,405,406,9,-12,-13,-14,24,-15,
        -16,544,501,585,502,403,574,4,501,502,500,585,573,574,390,40,
        4,390,403,22,-17,-18,-19,75,-20,-21,544,-22,236,492,202,35,
        495,5,497,40,506,35,495,497,506,501,502,500,255,40,244,5,
        40,35,-23,24,-24,-25,24,-26,154,236,240,672,673,674,35,679,
        672,681,685,673,674,236,303,35,240,250,35,-27,24,-28,311,24,
        -29,154,495,255,250,40,674,35,685,673,674,495,497,506,240,250,
        35,255,40,244,75,-30,-31,75,-32,-33,544,236,679,722,303,724,
        35,729,722,724,679,672,681,236,317,35,236,303,35,433,-34,-35,
        738,175,-36,544,495,200,497,498,202,500,501,502,500,495,497,506,
        200,498,202,175,175,175,513,514,515,175,182,175,154,156,200,502,
        195,202,500,156,195,196,501,502,500,200,187,202,200,498,202,538,
        539,540,541,175,543,544,501,571,572,573,574,575,576,572,578,571,
        580,575,501,502,500,585,573,574,588,589,75,591,592,593,544,585,
        492,580,598,574,600,585,573,574,571,580,575,546,548,549,492,598,
        600,613,614,615,616,617,618,154,545,492,552,598,549,600,626,627,
        628,545,552,553,492,598,600,546,548,549,638,639,24,641,642,24,
        544,795,
    };
    static const uint32_t replacements[]={
        0x00050000u,0x33aab6d9u,0x38ca48d5u,0xb5fe3671u,0x38ba4e06u,0xb803db22u,
        0x381368cbu,0xbac6fe92u,0xb7cbb038u,0x38d49997u,0x38a1dd5au,0x3f7ffaaau,
        0xbc50c5feu,0xba26469eu,0x3111e385u,0x39464abbu,0xbf7fffb0u,0x3b4a426au,
        0x3970ffb5u,0xb5719a02u,0xb89766a2u,0x00090000u,0xb97513fcu,0xb7e7fabau,
        0x2bf706c3u,0xb4acd19cu,0xb8f06e05u,0xb675ec73u,0x37361d00u,0xb7e50112u,
        0x396734a7u,0x3762c563u,0x39690381u,0x37ae7a6au,0xb9fe00b5u,0xb9fe7cdbu,
    };
    _Static_assert(sizeof source/sizeof *source==2184/4,"stair mesh size");
    for (unsigned i=0;i<sizeof source/sizeof *source;++i) {
        int word=source[i];
        if (word>=3184/4 || word<-(int)(sizeof replacements/sizeof *replacements)) return false;
        if (word>=0) memcpy(output+4*i,input+4*word,4);
        else memcpy(output+4*i,&replacements[-word-1],4);
    }
    return true;
}

static inline unsigned console_terrain(unsigned char *data,unsigned bytes) {
    if (!data) return 0;
    if (bytes==KAMINO_TERRAIN_SIZE && script_signature((char *)data,bytes)==0x77af2d45u) {
        static const unsigned flags[]={84020,84120,84420,84840,84940,85240,88200,89620};
        for (unsigned i=0;i<sizeof flags/sizeof *flags;++i) data[flags[i]]=0;
        kamino_surface(data+163520,0);
        kamino_surface(data+163644,1);
    }
    if (bytes!=RESCUE_TERRAIN_SIZE || script_signature((char *)data,bytes)!=0x40305271u)
        return bytes;
    unsigned char stairs[2184];
    if (!rescue_steps(data+191236,stairs)) return bytes;
    static const unsigned flags[]={155012,155112,157152,157352,157452,178380,178580};
    for (unsigned i=0;i<sizeof flags/sizeof *flags;++i) data[flags[i]]=0;
    // Row 8 has four groups containing 38 faces.
    static const unsigned counts[]={14,7,12,5};
    unsigned at=19696;
    for (unsigned i=0;i<4;++i) {
        unsigned count=counts[i];
        at+=20;
        for (unsigned j=0;j<count;++j,at+=100) data[at+96]=0;
    }
    memcpy(data+191236,stairs,sizeof stairs);
    // Keep the original local table and wall spline metadata. ReadTerrain
    // advances by halfword lengths, including the four-byte terminator.
    memmove(data+193420,data+194420,bytes-194420);
    uint32_t table=492736/2, length=sizeof stairs/2;
    memcpy(data,&table,4);
    memcpy(data+492736+4+53*52,&length,4);
    return bytes-1000;
}
