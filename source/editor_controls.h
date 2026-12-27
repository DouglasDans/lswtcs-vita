#pragma once
#include "face_icons.h"
#include "editor_legend.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

// Android 2.0.2.02, CustomiserMenu_Update and CustomiserMenu_Draw (menu 12).
typedef struct {
    MenuUpdate update;
    NativeMenuDraw draw;
    const unsigned char *packet;
    uint32_t *pad;
    const uint32_t *tag, *special, *cancel, *action, *accept;
    const uintptr_t *character;
    const int *mode, *stop, *quit, *saved, *demo;
    const float *fade;
} EditorBindings;

static EditorBindings editor_api;
static int (*editor_connected)(void);
static void (*editor_text)(char *,float,float,float,float,float,float,
                           int,int,int,int,float,int,int,int,int);

static bool editor_active(void) {
    const EditorBindings *e = &editor_api;
    return hud_menu_id() == 12 && !*hud_cutscene && !*e->stop && !*e->quit && !*e->saved &&
        !*e->demo && *e->character && *e->fade > 0.0f && e->packet[4] && !e->packet[5] &&
        e->packet[6] <= 1 && (unsigned)e->mode[0] <= 2 && (unsigned)e->mode[1] <= 2 &&
        *e->tag == 0x10 && *e->special == 0x20 && *e->cancel == 0x20 &&
        *e->accept == 0x40 && *e->action == 0x80 && ui_controller();
}

static void editor_update(LanguageMenu *menu) {
    const EditorBindings *e = &editor_api;
    if (!menu || menu->accepted || menu->cancelled || !editor_active() ||
        e->mode[0] == 1 || e->mode[1] == 1 || e->pad[2] != 0x10 || (e->pad[4] & ~0x10u)) {
        e->update(menu);
        return;
    }
    // Cancel reads only +8 at 0x22ec24. The editor merges +8 and +16 at
    // 0x22f024..40 before testing SPECIAL at 0x22f450. Expose that bit only
    // during this callback on a fresh Triangle edge. The game owns the name,
    // character selection, D-pad alphabet, confirmation and cancellation.
    e->pad[4] |= 0x20u;
    e->update(menu);
    e->pad[4] &= ~0x20u;
}

static void editor_draw(LanguageMenu *menu) {
    editor_api.draw(menu);
    if (!editor_active() || !*hud_strings || !*menu_alpha) return;
    int index = editor_api.packet[6];
    if (editor_api.mode[1-index] == 1) return;
    bool editing = editor_api.mode[index] == 1;
    char **t = *hud_strings;
    const char *primary = t[editing ? 725 : 333], *back = t[editing ? 728 : 709];
    if (!primary || !*primary || !back || !*back) return;
    char line[128];
    int n = snprintf(line, sizeof line, "%s  %s      %s  %s", editing ? cross_label() : triangle_label("Triangle"), primary, circle_label(), back);
    if (n <= 0 || (size_t)n >= sizeof line) return;
    char actions[128];
    if (!editing && editor_text && editor_connected() &&
        editor_action_labels(actions,sizeof actions,t,
            editor_random_available((const void *)*editor_api.character))) {
        // Fit each row independently. Keep the left edge clear of the portrait
        // at x=-0.775, drawn by CustomiserMenu_Draw at 0x230c68.
        editor_text(line,0.10f,0.89f,1,0.28f,0.28f,0.28f,0,255,224,125,1.30f,1,0,0,*menu_alpha);
        editor_text(actions,0.10f,0.76f,1,0.28f,0.28f,0.28f,0,255,224,125,1.30f,1,0,0,*menu_alpha);
        return;
    }
    legend_text(line,0.0f,0.86f,1.0f,0.28f,0.28f,0.28f,0,255,224,125,*menu_alpha);
}

static void install_editor_controls(so_module *module) {
    uintptr_t base = module->text_base;
    MenuEntry *menus = (void *)so_symbol(module, "GameMenuInfo");
    if (!menus || !hud_menu_id || !hud_cutscene || !ui_controller || !hud_strings ||
        !menu_alpha || !legend_text || menus[12].id != 12 ||
        menus[12].draw != base + 0x230384 || (uintptr_t)menus[12].update != base + 0x22e9cc)
        return;
    // Both update paths and draw resolve the same private state at 0x6bb7e0.
    if (*(const uint32_t *)(base + 0x22f9f8) != 0x0048cdd0 ||
        *(const uint32_t *)(base + 0x230034) != 0x0048c790 ||
        *(const uint32_t *)(base + 0x230cb0) != 0x0048b3f4 ||
        *(const uint32_t *)(base + 0x22ec24) != 0xe5900008 ||
        *(const uint32_t *)(base + 0x22f024) != 0xe893000d ||
        *(const uint32_t *)(base + 0x22f040) != 0xe1800003 ||
        *(const uint32_t *)(base + 0x22f450) != 0xe1130000) return;
    EditorBindings e = {
        .update = menus[12].update, .draw = (NativeMenuDraw)menus[12].draw,
        .mode = (const int *)(base + 0x6bb7ec), .fade = (const float *)(base + 0x6bb7e8),
        .packet = (void *)so_symbol(module, "MenuPacket"),
        .pad = (void *)so_symbol(module, "GamePad"),
        .tag = (void *)so_symbol(module, "GAMEPAD_TAG"),
        .special = (void *)so_symbol(module, "GAMEPAD_SPECIAL"),
        .cancel = (void *)so_symbol(module, "GAMEPAD_MENUCANCEL"),
        .action = (void *)so_symbol(module, "GAMEPAD_ACTION"),
        .accept = (void *)so_symbol(module, "GAMEPAD_MENUSELECT"),
        .character = (void *)so_symbol(module, "CharacterCustomiser"),
        .stop = (void *)so_symbol(module, "MenuStopDraw"),
        .quit = (void *)so_symbol(module, "customiser_quit"),
        .saved = (void *)so_symbol(module, "customiser_save_done"),
        .demo = (void *)so_symbol(module, "GAMEDEMO"),
    };
    if (!e.packet || !e.pad || !e.tag || !e.special || !e.cancel || !e.action ||
        !e.accept || !e.character || !e.stop || !e.quit || !e.saved || !e.demo) return;
    editor_api = e;
    uintptr_t text=so_symbol(module,"SmartTextEx"), connected=so_symbol(module,"Controller_IsConnected");
    if (text==base+0x3f2c60 && connected==base+0x166948 &&
        *(const uint32_t *)(base+0x22ec34)==0xe1110000 &&
        *(const uint32_t *)(base+0x22fe38)==0xe5c01006 &&
        *(const uint32_t *)(base+0x22f06c)==0xe0133000 &&
        *(const uint32_t *)(base+0x22f0b8)==0xe5940048 &&
        *(const uint32_t *)(base+0x22f0d8)==0xe5946170 &&
        *(const uint32_t *)(base+0x22f438)==0xe18050b1) {
        editor_connected=(int (*)(void))connected;
        editor_text=(void *)text;
    }
    menus[12].update = editor_update;
    menus[12].draw = (uintptr_t)editor_draw;
}
