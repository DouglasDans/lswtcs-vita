#pragma once
#include "pickup_layout.h"

// Split the three bundled switches into ten independent Force interactions.
// Build each from local pull-out definitions. The shared hashes on the AI,
// obstacle and flow files must all match before the scene is exposed.
static inline bool restore_temple(unsigned char *giz) {
    static const PickupLayout pickups={12273,346,345,1,temple_c_coordinates};
    static const struct {
        char name[16],suffix[3];
        unsigned char second,size,flags;
        uint16_t delay;
        float pose[4];
    } panels[]={
        {"force8","b4",51,196,4,0,{-42.18431854248047f,1.5087599754333496f,-8.549639701843262f,7.5f}},
        {"force9","b3",52,196,4,600,{-41.89476013183594f,1.5087599754333496f,-7.543799877166748f,7.5f}},
        {"force10","d7",0,168,36,0,{-42.53483963012695f,2.3241000175476074f,-8.587739944458008f,0.0f}},
        {"force11","d4",0,123,32,0,{-42.2376594543457f,2.3241000175476074f,-7.741919994354248f,0.0f}},
        {"force12","c5",0,168,32,0,{-41.658538818359375f,2.3241000175476074f,-7.818120002746582f,0.0f}},
        {"force13","c8",0,168,32,0,{-41.99382019042969f,2.3241000175476074f,-8.709659576416016f,0.0f}},
        {"force14","c7",0,123,32,0,{-41.79570007324219f,3.31469988822937f,-8.610599517822266f,0.0f}},
        {"force15","c4",0,123,32,0,{-41.460418701171875f,3.31469988822937f,-7.55903959274292f,0.0f}},
        {"force16","d6",0,123,32,0,{-42.230037689208984f,3.31469988822937f,-7.216139793395996f,0.0f}},
        {"force17","d9",0,123,32,0,{-42.60342025756836f,3.31469988822937f,-8.321040153503418f,0.0f}},
    };
    if (!giz || pack_word(giz+5293)!=3879 || giz[5298]!=24 ||
        memcmp(giz+5297+2047,"force19",8) || memcmp(giz+5297+3240,"force27",8) ||
        !apply_pickups(&pickups,giz,21500)) return false;
    unsigned char *force=giz+5297;
    const uint32_t size=4679;
    memcpy(force-4,&size,4);
    force[1]=31;
    memmove(force+2728,force+1928,21477-5297-1928);
    const unsigned char *pair=force+2847;
    unsigned char *out=force+1217;
    for (unsigned i=0;i<sizeof panels/sizeof panels[0];i++) {
        unsigned width=panels[i].size;
        if (width==196) {
            memcpy(out,pair,width);
            out[89]=panels[i].second;
        } else {
            if (width==168) {
                memcpy(out,pair,77);
                memcpy(out+77,pair+105,91);
            } else {
                memcpy(out,force+4040,123);
                memcpy(out+50,pair+50,10);
            }
            memset(out+32,0,4);
            out[40]=0;
            out[41]=panels[i].flags;
            out[48]=1;
        }
        memcpy(out,panels[i].name,16);
        memcpy(out+16,panels[i].pose,16);
        memcpy(out+60,panels[i].suffix,2);
        memcpy(out+(width==196?126:98),&panels[i].delay,2);
        out+=width;
    }
    if (out!=force+2728) return false;
    static const unsigned short starts[]={3,197,391,587,783,2847,3477,3792,3916,4040,4163};
    for (unsigned i=0;i<sizeof starts/sizeof starts[0];i++) {
        float duration=i<2?10.f:i<7?5.f:2.f;
        memcpy(force+starts[i]+28,&duration,4);
        if (i>=7) force[starts[i]+40]=18;
    }
    // The validated touch target patch also covers the four thermal objects.
    static const unsigned short flags[]={11719,11864,12009,12154};
    for (unsigned i=0;i<4;i++) giz[flags[i]+800]=5;
    return true;
}
