#pragma once
#include "face_icons.h"
#include "console_flow.h"
#include "picker_pulse.h"
#include "picker_cancel.h"
#include "picker_input.h"

static void (*free_update)(void);
static void (*free_draw)(void);
static const int *free_mode;
static int *free_choice;
static const unsigned char *menu_packet;
static float *choice_animation;
static void (*native_radar_pulse)(void *, const void *, bool);
static const int *portrait_paused;
static const unsigned char *picker_menus;
static const int *picker_level, *picker_paused;
static bool picker_input_verified;
static int (*native_collection_got)(int);
static _Thread_local bool picker_locked;

// Reuse the game's own availability result for the focused portrait.
// Calling Collection_Got again would overwrite the game's TempCollectID.
static __attribute__((noinline)) int picker_collection_got(int id) {
    uintptr_t site=(uintptr_t)__builtin_return_address(0)-ui_base;
    int result=native_collection_got(id);
    if (site==0x21bde4) picker_locked=!result;
    return result;
}

static bool solo_picker(void) {
    return *free_mode == 1 && hud_menu_id() == 17 && menu_packet[4] && !menu_packet[5];
}

// Hub_DrawFreePlaySelect emits the pulse before it checks TestForController.
// Keep DrawCharIcon, tag eligibility, autosave and all other radar calls.
static __attribute__((noinline)) void console_radar_pulse(void *system, const void *position,
                                                          bool alternate) {
    uintptr_t site = (uintptr_t)__builtin_return_address(0) - ui_base;
    if (site == 0x21bfd8 && hide_picker_pulse(site, alternate, solo_picker(), free_choice[0],
                                            ui_controller(), *hud_cutscene != 0)) return;
    if (site == 0x46c5fc && portrait_paused &&
        hide_portrait_pulse(site, alternate, hud_menu_id(), ui_controller(),
                            *portrait_paused != 0, *hud_cutscene != 0)) return;
    native_radar_pulse(system, position, alternate);
}

static void update_picker(void) {
    if (!solo_picker()) {
        free_update();
        return;
    }
    const int before = free_choice[0];
    SceCtrlData pad = {0};
    int count = sceCtrlPeekBufferPositive(0, &pad, 1);
    // Native selection promotes 1 -> 2 below zero (0x21b248), but Back is
    // ignored above zero (0x21b3a4). Present the exact boundary to the engine
    // on a single Circle press, never changing the choice or the input masks.
    float remaining = *choice_animation;
    if (before==0 && remaining<=0 && count>0 && picker_input_verified &&
        !*picker_paused && picker_cancel_ready() &&
        picker_exit_conflict(picker_cancel.pad,picker_menus,*picker_level,pad.buttons,free_update))
        return;
    bool undo = before == 1 && count > 0 &&
                remaining > 0 && remaining <= 0.75f && picker_cancel_ready() && picker_back_edge(pad.buttons);
    if (undo) *choice_animation = 0;
    free_update();
    if (undo) {
        if (!solo_picker()) return;
        // The native return uses the same 0.75 s curve in reverse. Start at
        // the current portrait position instead of snapping to the far end.
        if (free_choice[0] == 0 && *choice_animation == 0.75f)
            *choice_animation = 0.75f - remaining;
        else if (free_choice[0] == 1 && *choice_animation == 0)
            *choice_animation = remaining;
        return;
    }
    if (count > 0 && solo_picker() &&
        finish_choice(before, free_choice[0], *choice_animation, pad.buttons & SCE_CTRL_CIRCLE))
        free_choice[0] = 2;
}

static void draw_picker(void) {
    picker_locked=false;
    free_draw();
    if (!solo_picker() || !*hud_strings || !native_text) return;
    bool pending = free_choice[0] == 1 && *choice_animation > 0 &&
                   *choice_animation <= 0.75f && picker_cancel_ready();
    if (!pending && (free_choice[0] != 0 || *choice_animation > 0)) return;
    char *choose = (*hud_strings)[726], *leave = (*hud_strings)[pending ? 728 : 709];
    bool back_only=pending || (picker_locked && picker_cancel_ready());
    if (!leave || !*leave || (!back_only && (!choose || !*choose))) return;
    char label[112];
    int n = back_only ? snprintf(label,sizeof label,"%s  %s",circle_label(),leave) :
                      snprintf(label,sizeof label,"%s  %s      %s  %s",cross_label(),choose,circle_label(),leave);
    if (n > 0 && (size_t)n < sizeof label)
        native_text(label,0.0f,-0.88f,1.0f,0.31f,0.31f,0.31f,0,255,224,125,255);
}

static void install_free_play(so_module *module) {
    uintptr_t update = so_symbol(module, "_Z24Hub_UpdateFreePlaySelectv");
    uintptr_t draw = so_symbol(module, "_Z22Hub_DrawFreePlaySelectv");
    uintptr_t *update_slot = hud_slot(module, update);
    uintptr_t *draw_slot = hud_slot(module, draw);
    free_mode = (void *)so_symbol(module, "freeplaymode");
    free_choice = (void *)so_symbol(module, "freeplay_selected");
    menu_packet = (void *)so_symbol(module, "MenuPacket");
    if (!hud_menu_id || !hud_strings || !free_mode || !free_choice || !menu_packet ||
        !update_slot || !draw_slot || update != module->text_base + 0x21aacc ||
        draw != module->text_base + 0x21bac0) return;
    // Verified PC-relative timer in Hub_UpdateFreePlaySelect for Android 2.0.2.02.
    if (*(const uint32_t *)(module->text_base + 0x21b968) != 0x004a0bc4) return;
    choice_animation = (float *)(module->text_base + 0x6bb76c);
    install_picker_cancel(module);
    uintptr_t base=module->text_base;
    if (picker_cancel.pad && ui_base==base && *(const uint32_t *)(base+0x21ad98)==0xe7911280 &&
        *(const uint32_t *)(base+0x21adac)==0xe1120001 &&
        *(const uint32_t *)(base+0x21b388)==0x958d0014) {
        picker_menus=(void *)so_symbol(module,"GameMenu");
        picker_level=(void *)so_symbol(module,"GameMenuLevel");
        picker_paused=(void *)so_symbol(module,"Paused");
        picker_input_verified=(uintptr_t)picker_menus==base+0x736980 &&
            (uintptr_t)picker_level==base+0x65523c && (uintptr_t)picker_paused==base+0x8118a4;
    }
    uintptr_t got=so_symbol(module,"_Z14Collection_Goti");
    uintptr_t *got_slot=hud_slot(module,got);
    if (ui_base==base && got==base+0x4e5b1c && (uintptr_t)got_slot==base+0x63f960 &&
        *(const uint32_t *)(base+0x21bde0)==0xebfcd035 &&
        *(const uint32_t *)(base+0x21b28c)==0xebfcd30a) {
        native_collection_got=(int (*)(int))got;
        *got_slot=(uintptr_t)picker_collection_got;
    }
    free_update = (void *)update;
    free_draw = (void *)draw;
    *update_slot = (uintptr_t)update_picker;
    *draw_slot = (uintptr_t)draw_picker;
    uintptr_t pulse = so_symbol(module, "_ZN11MechSystems13NewRadarPulseERK5VuVecb");
    uintptr_t *slot = hud_slot(module, pulse);
    if (slot && ui_base == module->text_base && ui_controller && hud_cutscene &&
        pulse == ui_base + 0x473854 && *(const uint32_t *)(ui_base + 0x21bfd4) == 0xebfcd6c0) {
        // Validate the independent in-level call and its false alternate flag.
        if (*(const uint32_t *)(ui_base + 0x46c5f4) == 0xe3a02000 &&
            *(const uint32_t *)(ui_base + 0x46c5f8) == 0xebf39537)
            portrait_paused = (void *)so_symbol(module, "Paused");
        native_radar_pulse = (void *)pulse;
        *slot = (uintptr_t)console_radar_pulse;
    }
}
