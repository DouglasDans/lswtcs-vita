#pragma once
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

// HothBattleE_UpdateWave emits a case-sensitive formatted name. Route only
// that call, even if an unrelated level happens to use the same state name.
static inline const char *hoth_cut(uintptr_t caller, const char *name) {
    if (caller != 0x2920a4 || !name || strncmp(name,"CamCutLow_",10)) return name;
    static const char *const cuts[] = {"CamCut_1","CamCut_2","CamCut_3","CamCut_4"};
    if (name[10] < '1' || name[10] > '4' || name[11]) return name;
    return cuts[name[10] - '1'];
}

// Each native group spans 40 bytes. Restore the full initial quotas only
// before StartNewWave's first spawn, never on later UpdateWave refills.
// Leave live counts (+34), spawn slots, timers and the device tier alone.
static inline void hoth_counts(uint8_t *m, uintptr_t caller, int index) {
    if (caller != 0x292ae4 || index != 0) return;
    if ((m[1] == 1 || m[1] == 2) && m[196] == 1 &&
        m[32] == 5 && m[33] == 5 && !m[34]) {
        m[32] = m[33] = 9;
    } else if (m[1] == 4 && m[196] == 3 &&
               m[32] == 2 && m[33] == 2 && !m[34] &&
               m[72] == 2 && m[73] == 2 && !m[74] &&
               m[112] == 1 && m[113] == 1 && !m[114]) {
        m[32] = m[33] = 3;
        m[72] = m[73] = 5;
    }
}

static uintptr_t hoth_base;
static uint8_t *hoth_melee;
static int (*hoth_spawn_native)(int);
static int (*hoth_state_native)(void *, const char *);

static __attribute__((noinline)) int hoth_spawn(int index) {
    uintptr_t caller = (uintptr_t)__builtin_return_address(0) - hoth_base;
    hoth_counts(hoth_melee,caller,index);
    return hoth_spawn_native(index);
}

static __attribute__((noinline)) int hoth_state(void *script, const char *name) {
    uintptr_t caller = (uintptr_t)__builtin_return_address(0) - hoth_base;
    return hoth_state_native(script,hoth_cut(caller,name));
}

static bool install_hoth_waves(so_module *module) {
    uintptr_t base = module->text_base;
    uintptr_t melee = so_symbol(module,"melee");
    uintptr_t spawn = so_symbol(module,"_Z22SpawnMeleeCreatureTypei");
    uintptr_t state = so_symbol(module,"AIScriptSetBaseScriptStateByName");
    if (!base || melee != base+0x6c7c7c || spawn != base+0x292b3c ||
        state != base+0x3a4124) return false;

    uintptr_t *a = hud_slot(module,spawn), *b = hud_slot(module,state);
    if (!a || !b || a == b) return false;
    uint32_t spawn_call, state_call;
    memcpy(&spawn_call,(const void *)(base+0x292ae0),sizeof spawn_call);
    memcpy(&state_call,(const void *)(base+0x2920a0),sizeof state_call);
    if (spawn_call != 0xebfb069e || state_call != 0xebfaf113) return false;

    hoth_base = base;
    hoth_melee = (uint8_t *)melee;
    hoth_spawn_native = (int (*)(int))spawn;
    hoth_state_native = (int (*)(void *,const char *))state;
    *a = (uintptr_t)hoth_spawn;
    *b = (uintptr_t)hoth_state;
    return true;
}
