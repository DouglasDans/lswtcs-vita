#pragma once
#include "face_icons.h"
#include <string.h>

typedef struct {
    const uint32_t *tag, *accept, *cancel, *skip;
    const int *hidden;
} TitleLegal;

static TitleLegal title_api;

static bool title_legal_ready(void) {
    return title_api.tag && *title_api.tag == 0x10 && *title_api.accept == 0x40 &&
           *title_api.cancel == 0x20 && *title_api.skip == 0x840 &&
           !*title_api.hidden && hud_menu_id() == 1 && main_options_ready();
}

static bool title_three_rows(const void *menu) {
    int16_t last;
    memcpy(&last, (const unsigned char *)menu + 0x12, sizeof last);
    return last == 2;
}

static bool title_legal_row(uintptr_t site, const void *menu, const char *text, int alpha) {
    if (site != 0x192f48 || !menu || !text || !*text || !title_legal_ready()) return false;
    char line[112];
    int n = snprintf(line,sizeof line,"%s  %s",triangle_label("Triangle"),text);
    if (n <= 0 || (size_t)n >= sizeof line) return false;
    // NewMenu calls draw once with MenuStopDraw set, then sets the last cursor
    // index to the number of DrawMenuEntryEx calls minus one (0x3f500c..34).
    if (*storage_stop_draw) return true;
    if (!title_three_rows(menu)) return false;
    if (alpha > 0)
        legend_text(line,0.0f,-0.88f,1.0f,0.27f,0.27f,0.27f,0,255,224,125,alpha);
    return true;
}

static bool title_legal_update(LanguageMenu *menu) {
    if (!menu || menu->accepted || menu->cancelled || (unsigned)menu->selected > 2 ||
        !title_legal_ready() || *storage_stop_draw || !title_three_rows(menu)) return false;
    // UpdateMenu writes the filtered press edge at 0x3f5fe4. Honor the same
    // input and transition guards as native Accept before routing Triangle.
    const unsigned char *p = (const unsigned char *)menu;
    uint32_t edge, blocked;
    float active, elapsed, duration;
    memcpy(&edge,p+0x44,sizeof edge);
    if (edge != 0x10) return false;
    memcpy(&active,p+4,sizeof active);
    memcpy(&elapsed,p+0x18,sizeof elapsed);
    memcpy(&duration,p+0x1c,sizeof duration);
    memcpy(&blocked,p+0xd8,sizeof blocked);
    if (blocked || !(active > 0) || !(elapsed >= duration)) return false;

    // Run the original fourth action, including country detection and menu 30.
    // Leave the actual cursor at +0x0a and the global gamepad state alone.
    int selected = menu->selected;
    menu->selected = 3;
    menu->accepted = 1;
    original_main_update(menu);
    menu->selected = selected;
    menu->accepted = 0;
    return true;
}

static void install_title_legal(so_module *module) {
    uintptr_t base = module->text_base;
    TitleLegal api = {
        .tag = (void *)so_symbol(module,"GAMEPAD_TAG"),
        .accept = (void *)so_symbol(module,"GAMEPAD_MENUSELECT"),
        .cancel = (void *)so_symbol(module,"GAMEPAD_MENUCANCEL"),
        .skip = (void *)so_symbol(module,"GAMEPAD_SKIP"),
        .hidden = (void *)so_symbol(module,"newgame_menudrawoff")
    };
    if (!api.tag || !api.accept || !api.cancel || !api.skip || !api.hidden ||
        !legend_text || !storage_stop_draw ||
        *(const uint32_t *)(base+0x192f44) != 0xebfef454 ||
        *(const uint32_t *)(base+0x1926a8) != 0x00000128 ||
        *(const uint32_t *)(base+0x192894) != 0xebfeef64 ||
        *(const uint32_t *)(base+0x3f5030) != 0xe2411001 ||
        *(const uint32_t *)(base+0x3f5fe4) != 0xe580a044) return;
    title_api = api;
}
