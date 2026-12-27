#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

// Android sets the touch rocket target bit even on the controller path.
// These named objects have the bit clear on both console releases.
// Keep the condition code, registers and all other flags (ORR -> BIC).
static inline bool clear_touch_sites(uint8_t *code,size_t size,const uint16_t *sites,
                                     size_t count,uint8_t condition) {
    const uint8_t set[]={2,0x10,0x81,condition};
    for (size_t i=0;i<count;i++)
        if (sites[i]>size || size-sites[i]<4 || memcmp(code+sites[i],set,4)) return false;
    for (size_t i=0;i<count;i++) code[sites[i]+2]=0xc1;
    return true;
}

static inline bool object_target_image(void *image,size_t bytes) {
    static const struct {
        uint32_t start,length,signature;
        uint8_t count,condition;
        uint16_t sites[18];
    } scenes[]={
        // Rescue C, two flower tubs and twelve balcony windows.
        {0x272e8c,0x4b4,0xb1f4fe2a,14,0x13,{0x118,0x144,0x180,0x1c0,0x200,0x240,0x280,
            0x2c0,0x300,0x340,0x380,0x3c0,0x400,0x438}},
        // Temple C, four thermal targets.
        {0x285df8,0x3e4,0xe84185ba,4,0x13,{0x160,0x180,0x1a0,0x1c0}},
        // Mos Eisley A, evap_061.
        {0x287b78,0x3b8,0xcba4dcbe,1,0xe3,{0x314}},
        // RescueA
        {0x272dec,0x9c,0x0d74db40u,4,0x13,{0x20,0x40,0x60,0x80}},
        // RescueE
        {0x273340,0x2c,0xf4a7afacu,1,0x13,{0x1c}},
        // RetakeE
        {0x27a538,0x1e4,0x979e8c26u,1,0x13,{0x28}},
        // TempleA
        {0x285da4,0x54,0x4dd077d2u,2,0x13,{0x20,0x40}},
        // TatooineA
        {0x28768c,0x21c,0x53f2fc64u,2,0x13,{0xb0,0xd0}},
        // DeathStarEscapeC
        {0x28b278,0xcc,0xf0e1dee7u,1,0x13,{0x44}},
        // CloudCityTrapA
        {0x28f144,0xcc,0x9ddabc13u,1,0x13,{0x9c}},
        // DagobahC
        {0x29084c,0xac,0xae2a0fe0u,1,0x13,{0x84}},
        // EmperorFightA
        {0x294a6c,0x570,0x50eebaf4u,3,0x13,{0x28c,0x2ac,0x2d4}},
        // JabbasPalaceA
        {0x2965f4,0x7c,0x6dd78ab4u,2,0x13,{0x40,0x60}},
        // JabbasPalaceB
        {0x296740,0x80,0xb82b1e1eu,1,0x13,{0x60}},
        // SenateA
        {0x29a0b0,0x294,0x22a5ef58u,18,0x13,{0x20,0x40,0x60,0x80,0xa0,0xc0,0xe0,0x100,
            0x120,0x140,0x160,0x180,0x1a0,0x1c0,0x1e0,0x200,0x220,0x240}},
        // NewTown iterates over the ten numbered house targets.
        {0x29a344,0xf4,0x4696ab27u,1,0xe3,{0x98}}
    };
    if (!image || bytes!=6910112) return false;
    for (size_t i=0;i<sizeof scenes/sizeof scenes[0];i++) {
        const uint8_t *code=(uint8_t *)image+scenes[i].start;
        uint32_t hash=2166136261u;
        for (unsigned j=0;j<scenes[i].length;j++) hash=(hash^code[j])*16777619u;
        if (hash!=scenes[i].signature) return false;
    }
    for (size_t i=0;i<sizeof scenes/sizeof scenes[0];i++)
        if (!clear_touch_sites((uint8_t *)image+scenes[i].start,scenes[i].length,
                               scenes[i].sites,scenes[i].count,scenes[i].condition)) return false;
    return true;
}
