#pragma once
#include "pad_tap.h"
#include <psp2/kernel/processmgr.h>

typedef struct {
    void (*read)(unsigned,unsigned *);
    const uintptr_t *player;
    const int *players, *new_level, *new_mode, *menu_level;
    const unsigned char *menus;
} PadReader;
static PadReader pad_reader;
static PadTaps pad_taps;

static uintptr_t tap_actor(void) {
    if (*pad_reader.players!=1 || !*pad_reader.player || *hud_paused || *hud_cutscene ||
        *pad_reader.new_level || *pad_reader.new_mode || *pause_api.demo ||
        *storage_input.client || *storage_input.host || *pad_reader.menu_level!=0)
        return 0;
    int16_t id;
    memcpy(&id,pad_reader.menus+20,sizeof id);
    return id==-1 ? *pad_reader.player : 0;
}

// Use a distinct identity for each stack level and for the pending
// portrait animation. No press can carry over from gameplay or another phase.
static uintptr_t picker_tap_key(bool *pending) {
    if (!picker_input_verified || *picker_paused || (unsigned)*picker_level>=10 ||
        !solo_picker() || !picker_cancel_ready()) return 0;
    const unsigned char *menu=picker_menus+*picker_level*0x268c;
    float active,elapsed,duration;
    memcpy(&active,menu+4,4);
    memcpy(&elapsed,menu+0x18,4);
    memcpy(&duration,menu+0x1c,4);
    if (!(active>0 && elapsed>=duration) || menu[0xf5] || picker_word(menu+0xd8)) return 0;
    if (!free_choice[0] && *choice_animation<=0) return (uintptr_t)menu;
    if (free_choice[0]==1 && *choice_animation>0 && *choice_animation<=0.75f) {
        *pending=true;
        return (uintptr_t)(menu+1);
    }
    return 0;
}

static void read_physical_buttons(unsigned device,unsigned *buttons) {
    if (device!=1) {
        pad_reader.read(device,buttons);
        return;
    }
    // Consume before the engine snapshot. A concurrent press that also
    // appears in the native snapshot is rejected by previous on the next read.
    unsigned edges=atomic_exchange_explicit(&pad_taps.edges,0,memory_order_acquire);
    pad_reader.read(device,buttons);
    uint32_t now=sceKernelGetProcessTimeLow();
    bool pending=false;
    uintptr_t picker=picker_tap_key(&pending);
    *buttons=picker ? picker_tap_sample(&pad_taps,*buttons,edges,picker,pending,now)
                    : pad_tap_sample(&pad_taps,*buttons,edges,tap_actor(),now);
}

static void install_pad_reader(so_module *module) {
    uintptr_t base=module->text_base;
    uintptr_t read=so_symbol(module,"_ZN15NuInputDevicePS13ReadButtonsPSEjPj");
    uintptr_t *slot=hud_slot(module,read);
    if (!slot || read!=base+0x5b7d80 || (uintptr_t)slot!=base+0x645e70 ||
        *(const uint32_t *)(base+0x5b9988)!=0xebeea517 ||
        *(const uint32_t *)(base+0x5b7da4)!=0xe5810000 ||
        !hud_paused || !hud_cutscene || !pause_api.demo ||
        !storage_input.client || !storage_input.host) return;
    PadReader p={
        (void *)read,(void *)so_symbol(module,"player"),(void *)so_symbol(module,"PLAYERCOUNT"),
        (void *)so_symbol(module,"NewLData"),(void *)so_symbol(module,"NewMode"),
        (void *)so_symbol(module,"GameMenuLevel"),(void *)so_symbol(module,"GameMenu")
    };
    if ((uintptr_t)p.player!=base+0x804b08 || (uintptr_t)p.players!=base+0x804b10 ||
        (uintptr_t)p.new_level!=base+0x811414 || (uintptr_t)p.new_mode!=base+0x6b8f10 ||
        (uintptr_t)p.menu_level!=base+0x65523c || (uintptr_t)p.menus!=base+0x736980) return;
    pad_reader=p;
    *slot=(uintptr_t)read_physical_buttons;
}
