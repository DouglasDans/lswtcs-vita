#pragma once
#include <stdatomic.h>
#include "story_scripts.h"
#include "encounters.h"

typedef struct { uint16_t start, bytes, count; } HubSlice;

static inline bool hub_copy(char *out, unsigned capacity, const char *raw, unsigned n,
                            const HubSlice *parts, size_t count) {
    unsigned used=0;
    for (size_t i=0;i<count;++i) {
        HubSlice part=parts[i];
        if (!part.bytes || !part.count || part.start>n || part.bytes>n-part.start ||
            part.count>(capacity-used)/part.bytes) return false;
        for (unsigned j=0;j<part.count;++j) {
            memcpy(out+used,raw+part.start,part.bytes);
            used+=part.bytes;
        }
    }
    return used==capacity;
}

// Android 2.0.2.02 map/ai/level1.scp. Reuse each room's existing locator,
// CreateCreatures line and transition. Console entry counts are 13 in the bar,
// 6/8/8/8/8/8 in the episodes and 12/12/3 in the junkyard, bonus and bounty.
// The first occurrence is inside the preceding slice. Repeats add the rest.
static inline StoryData hub_population(const char *raw, unsigned n) {
    static const HubSlice parts[]={
        {0,736,1}, {1132,138,1}, {1179,91,12}, {2002,30,1},
        {1270,118,1}, {1418,51,1}, {1573,1159,1}, {3127,138,1},
        {3174,91,5}, {3795,30,1}, {3265,118,1}, {3413,51,1},
        {3563,432,1}, {4390,138,1}, {4437,91,7}, {5058,30,1},
        {4528,118,1}, {4676,51,1}, {4826,432,1}, {5652,138,1},
        {5699,91,7}, {6319,30,1}, {5790,118,1}, {5938,50,1},
        {6087,432,1}, {6914,138,1}, {6961,91,7}, {7582,30,1},
        {7052,118,1}, {7200,51,1}, {7350,432,1}, {8177,138,1},
        {8224,91,7}, {8846,30,1}, {8315,119,1}, {8464,51,1},
        {8614,432,1}, {9441,138,1}, {9488,91,7}, {10110,30,1},
        {9579,119,1}, {9728,51,1}, {9878,432,1}, {10705,138,1},
        {10752,91,11}, {11374,30,1}, {10843,119,1}, {10992,51,1},
        {11142,426,1}, {11945,135,1}, {11992,88,11}, {12593,27,1},
        {12080,113,1}, {12223,48,1}, {12367,421,1}, {13053,136,1},
        {13100,89,2}, {13628,28,1}, {13189,705,1}
    };
    static char script[16103];
    static atomic_uint status;
    if (!raw || n!=13894 || script_signature(raw,n)!=0x79fcbf3fu) return (StoryData){0};
    unsigned state=0;
    if (atomic_compare_exchange_strong(&status,&state,1)) {
        bool valid=hub_copy(script,sizeof script,raw,n,parts,sizeof parts/sizeof parts[0]) &&
                   script_signature(script,sizeof script)==0x09708b4cu;
        state=valid?2:3;
        atomic_store(&status,state);
    }
    return state==2 ? (StoryData){script,sizeof script} : (StoryData){0};
}
