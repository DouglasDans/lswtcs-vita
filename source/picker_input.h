#pragma once
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

static inline uint32_t picker_word(const unsigned char *p) {
    uint32_t value;
    memcpy(&value,p,sizeof value);
    return value;
}

// Before selection only. Hub_UpdateFreePlaySelect reads the underlying
// pad's press edge, not the mirrored GamePad edge used by most menus.
static inline bool picker_exit_conflict(const unsigned char *gamepad, const unsigned char *menus,
                                        int level, uint32_t buttons, void (*update)(void)) {
    if (buttons!=0x6000 || (unsigned)level>=10 || picker_word(gamepad+8)!=0x60) return false;
    const unsigned char *menu=menus+level*0x268c;
    if (menu[0xf5] || picker_word(menu+0x44)!=0x60 ||
        picker_word(menu+100)!=0x40 || picker_word(menu+104)!=0x20) return false;
    unsigned char *pad;
    memcpy(&pad,gamepad,sizeof pad);
    if (!pad || picker_word(pad+0x80)!=0x60 || picker_word(pad+0x88)!=0x60) return false;
    pad[0x88]=0x20;
    update();
    if (picker_word(pad+0x88)==0x20) pad[0x88]=0x60;
    return true;
}
