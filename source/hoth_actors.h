#pragma once
#include "encounters.h"

typedef struct { uint16_t at; uint8_t expected; } HothField;

static inline bool clear_hoth_fields(unsigned char *ai, unsigned size,
                                     const HothField *fields, unsigned count) {
    for (unsigned i=0; i<count; ++i)
        if (fields[i].at>=size || ai[fields[i].at]!=fields[i].expected) return false;
    for (unsigned i=0; i<count; ++i) ai[fields[i].at]=0;
    return true;
}

// AISysLoadEx maps actor +78 to the spawn set and +93 to the flags
// checked by InitAICreatures (0x17e310). Both consoles keep the initial
// AT-STs outside the dynamic refill set and include all five Snowspeeders.
// Preserve the Android graph, the device tier and the separate SCP patches.
static inline bool hoth_actor_pack(unsigned char *pack, size_t available, bool waves_ready) {
    static const HothField walkers[]={
        {2594,2},{2609,32},{2759,2},{2774,32},{2924,2},{3254,2},{3269,32},
        {3419,2},{3434,32},{3584,2},{3749,2},{3914,2},{4079,2}
    };
    static const HothField speeders[]={{4533,32},{4714,32},{4895,32}};
    if (!pack || available<24 || pack_word(pack)!=0x1234567a) return false;
    unsigned size=pack_word(pack+8);
    bool wave_scene=size==22897;
    if ((wave_scene ? !waves_ready : size!=10156) || size>available ||
        pack_word(pack+4)!=(wave_scene?9u:10u)) return false;

    // Both archives store the AI2 at item 8. Check the directory and
    // every payload byte before touching the in-memory actor records.
    const unsigned char *item=pack+24+7*28;
    unsigned offset=wave_scene?13065:3675, length=wave_scene?6474:5443;
    if (pack_word(item+4)!=offset || pack_word(item+8)!=length ||
        script_signature((char *)pack+24,size-24)!=(wave_scene?0xf361659du:0xe318b889u))
        return false;
    const HothField *fields=wave_scene?speeders:walkers;
    unsigned count=wave_scene?sizeof speeders/sizeof *speeders:sizeof walkers/sizeof *walkers;
    unsigned char *ai=pack+offset;
    if (!clear_hoth_fields(ai,length,fields,count)) return false;
    if (script_signature((char *)ai,length)==(wave_scene?0x6f7ed172u:0x36a5d6c1u)) return true;
    for (unsigned i=0; i<count; ++i) ai[fields[i].at]=fields[i].expected;
    return false;
}
