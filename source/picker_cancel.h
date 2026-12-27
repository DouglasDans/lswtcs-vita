#pragma once
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "picker_edges.h"

typedef struct {
    const unsigned char *pad;
    const uint32_t *cancel, *accept;
    const int *demo, *client, *host;
} PickerCancel;
static PickerCancel picker_cancel;

static bool picker_cancel_ready(void) {
    const PickerCancel *p=&picker_cancel;
    return p->pad && ui_controller && hud_cutscene && !*hud_cutscene && !*p->demo &&
           !*p->client && !*p->host && *p->cancel==0x20 && *p->accept==0x40 && ui_controller();
}

static bool picker_back_edge(uint32_t buttons) {
    // ReadPad copies the current mask at +0x80 and press edges at +0x88.
    const unsigned char *pad;
    uint32_t mirror,edge,held;
    memcpy(&pad,picker_cancel.pad,sizeof pad);
    if (!pad) return false;
    memcpy(&mirror,picker_cancel.pad+8,sizeof mirror);
    memcpy(&edge,pad+0x88,sizeof edge);
    memcpy(&held,pad+0x80,sizeof held);
    return picker_cancel_input(buttons,mirror,edge,held);
}

static void install_picker_cancel(so_module *module) {
    uintptr_t base=module->text_base;
    PickerCancel p={
        .pad=(void *)so_symbol(module,"GamePad"),
        .cancel=(void *)so_symbol(module,"GAMEPAD_MENUCANCEL"),
        .accept=(void *)so_symbol(module,"GAMEPAD_MENUSELECT"),
        .demo=(void *)so_symbol(module,"GAMEDEMO"),
        .client=(void *)so_symbol(module,"netclient"),
        .host=(void *)so_symbol(module,"nethost")
    };
    if ((uintptr_t)p.pad!=base+0x814814 || !p.cancel || !p.accept || !p.demo || !p.client || !p.host ||
        *(const uint32_t *)(base+0x49a390)!=0xe5940080 ||
        *(const uint32_t *)(base+0x21ab48)!=0xed970a17 ||
        *(const uint32_t *)(base+0x21ab54)!=0xda000004 ||
        *(const uint32_t *)(base+0x21ada4)!=0xe5911088 ||
        *(const uint32_t *)(base+0x21add8)!=0xe1120001 ||
        *(const uint32_t *)(base+0x21b248)!=0x47830106 ||
        *(const uint32_t *)(base+0x21b398)!=0xed980a17 ||
        *(const uint32_t *)(base+0x21b3a4)!=0x8a00000c ||
        *(const uint32_t *)(base+0x21b3b4)!=0xe7831106) return;
    picker_cancel=p;
}
