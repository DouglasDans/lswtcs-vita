#pragma once
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

// Areas_ConfigureList returns 156-byte records. Both console editions mark
// these six time trials as optional. Keep their IDs, timers and saves intact.
static inline bool optional_trials(unsigned char *data, int count) {
    static const char *const names[]={
        "Senate","Utapau","Hoth","NB_Kamino","NB_Kashyyyk","NB_Dagobah"
    };
    if (!data || count!=69) return false;
    for (unsigned i=0;i<6;i++) {
        const unsigned char *area=data+(60+i)*156;
        if (memcmp(area,"NewBonus\\",9) || memcmp(area+9,names[i],strlen(names[i])+1) ||
            memcmp(area+64,names[i],strlen(names[i])+1) ||
            area[122]!=4 || area[123] || area[124]!=60+i || area[125]!=2 ||
            area[132]!=44 || area[133]!=1) return false;
    }
    for (unsigned i=60;i<66;i++) data[i*156+123]=0x28;
    return true;
}

// The completion totals and recalculation already honor no_completion_points.
// The best-time path in InitStatusScreen needs the same check before issuing
// the reward. Still store the improved time at 0x17152c. The status packet
// carries the active area at +20 (0x171218) on this bonus-only branch.
enum { TRIAL_SITE=0x17149c };
static const uint32_t trial_status[]={
    0xe5992014, // ldr r2,[r9,#20]
    0xe5d2507b, // ldrb r5,[r2,#123]
    0xe3150020, // tst r5,#32
    0xe3a05000, // mov r5,#0
    0x1a00001e  // bne 0x17152c
};

static inline bool trial_image(void *image,size_t size) {
    if (!image || size!=6910112) return false;
    unsigned char *data=image;
    uint32_t hash=2166136261u;
    for (unsigned i=0x171100;i<0x171538;i++) hash=(hash^data[i])*16777619u;
    if (hash!=0x5937e5bau) return false;
    memcpy(data+TRIAL_SITE,trial_status,sizeof trial_status);
    return true;
}
