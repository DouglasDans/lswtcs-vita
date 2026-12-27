#include <assert.h>
#include <stdint.h>
#include <string.h>

typedef struct {
    uintptr_t text_base, spawn, state;
} so_module;

static uintptr_t so_symbol(so_module *m, const char *name) {
    if (!strcmp(name,"melee")) return m->text_base + 0x6c7c7c;
    if (!strcmp(name,"_Z22SpawnMeleeCreatureTypei")) return m->text_base + 0x292b3c;
    if (!strcmp(name,"AIScriptSetBaseScriptStateByName")) return m->text_base + 0x3a4124;
    return 0;
}

static uintptr_t *hud_slot(so_module *m, uintptr_t address) {
    if (address == m->spawn) return &m->spawn;
    if (address == m->state) return &m->state;
    return NULL;
}

#include "../source/hoth_waves.h"

int main(void) {
    static uint32_t code[0xb00 / 4];
    uintptr_t base = (uintptr_t)code - 0x292000;
    so_module m = {base,base+0x292b3c,0};
    code[0xae0/4] = 0xebfb069e;
    code[0xa0/4] = 0xebfaf113;
    assert(!install_hoth_waves(&m));
    assert(m.spawn == base+0x292b3c);
    m.state = base+0x3a4124;
    code[0xa0/4] ^= 1;
    assert(!install_hoth_waves(&m));
    assert(m.spawn == base+0x292b3c && m.state == base+0x3a4124);
    code[0xa0/4] ^= 1;
    assert(install_hoth_waves(&m));
    assert(m.spawn == (uintptr_t)hoth_spawn && m.state == (uintptr_t)hoth_state);

    const char *cuts[] = {"CamCutLow_1","CamCutLow_2","CamCutLow_3","CamCutLow_4"};
    const char *expected[] = {"CamCut_1","CamCut_2","CamCut_3","CamCut_4"};
    for (unsigned wave = 1; wave <= 4; ++wave) {
        const char *name = cuts[wave-1];
        assert(!strcmp(hoth_cut(0x2920a4,name),expected[wave-1]));
        assert(hoth_cut(0x2920a8,name) == name);
        uint8_t data[200] = {0}, wanted[200];
        data[1] = wave;
        data[196] = wave == 4 ? 3 : 1;
        data[32] = data[33] = wave <= 2 ? 5 : 2;
        if (wave == 4) {
            data[72] = data[73] = 2;
            data[112] = data[113] = 1;
        }
        memcpy(wanted,data,sizeof data);
        hoth_counts(data,0x292104,0);
        hoth_counts(data,0x292ae4,1);
        assert(!memcmp(data,wanted,sizeof data));
        if (wave <= 2) wanted[32] = wanted[33] = 9;
        if (wave == 4) {
            wanted[32] = wanted[33] = 3;
            wanted[72] = wanted[73] = 5;
        }
        hoth_counts(data,0x292ae4,0);
        hoth_counts(data,0x292ae4,0);
        assert(!memcmp(data,wanted,sizeof data));
    }
    uint8_t busy[200] = {[1]=4,[196]=3,[32]=2,[33]=2,[72]=2,[73]=2,[74]=1,[112]=1,[113]=1};
    hoth_counts(busy,0x292ae4,0);
    assert(busy[32]==2 && busy[72]==2);
    const char *other[] = {NULL,"","CamCutLow_0","CamCutLow_5","CamCutLow_12","CamCut_1"};
    for (unsigned i = 0; i < sizeof other / sizeof other[0]; ++i)
        assert(hoth_cut(0x2920a4,other[i]) == other[i]);
    return 0;
}
