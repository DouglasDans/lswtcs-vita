#pragma once
#include "encounters.h"

// The local bridge_2b collision mesh is baked into the closed pose.
// Undo that pose before TerrainInitEx attaches a mesh to a moving object.
static inline void bridge_local(float *p, bool normal) {
    const float c=0.8039522171f,s=0.5946938992f;
    float x=p[0],y=p[1];
    if (!normal) {
        x+=7.2359929085f-7.9781398773f;
        y+=1.4845241308f+0.8762999773f;
        p[2]+=-10.4393997192f+11.2019777298f;
    }
    p[0]=c*x+s*y;
    p[1]=c*y-s*x;
}

static inline void bridge_bounds(float *bounds,unsigned axis,float value,bool first) {
    if (first || value<bounds[axis*2]) bounds[axis*2]=value;
    if (first || value>bounds[axis*2+1]) bounds[axis*2+1]=value;
}

enum { BONUS_TERRAIN_SIZE=299312 };
static inline bool bridge_terrain(unsigned char *data,size_t bytes) {
    static const unsigned counts[]={10,10,16,10};
    static const float pivot[]={7.9781398773f,-0.8762999773f,-11.2019777298f};
    if (!data || bytes!=BONUS_TERRAIN_SIZE ||
        script_signature((const char *)data,bytes)!=0xe09e467au) return false;
    // Face order is local. Restore the directional contact mask of
    // the matching moving faces after conversion from the static pose.
    unsigned index=0;
    unsigned char *group=data+292076;
    for (unsigned i=0;i<4;i++) {
        unsigned char *face=group+20;
        float bounds[4]={0};
        for (unsigned j=0;j<counts[i];j++,face+=100) {
            float f[24];
            memcpy(f,face,sizeof f);
            for (unsigned k=0;k<4;k++) {
                float *p=f+6+k*3;
                bridge_local(p,false);
                for (unsigned axis=0;axis<3;axis++) bridge_bounds(f,axis,p[axis],!k);
                bridge_bounds(bounds,0,p[0],!j && !k);
                bridge_bounds(bounds,1,p[2],!j && !k);
            }
            bridge_local(f+18,true);
            bridge_local(f+21,true);
            memcpy(face,f,sizeof f);
            switch (index) {
                case 0: case 10: case 29: face[99]=3; break;
                case 7: case 8: case 16: case 17:
                case 26: case 40: case 42: face[98]=2; break;
                case 30: face[98]=3; break;
            }
            ++index;
        }
        memcpy(group+4,bounds,sizeof bounds);
        group=face;
    }
    // Source instance 20 maps to object 2 in the local INID table.
    unsigned char *entry=data+299260;
    memcpy(entry+4,pivot,sizeof pivot);
    entry[16]=1;
    entry[18]=20;
    entry[40]=1;
    return true;
}
