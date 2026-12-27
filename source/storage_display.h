#pragma once
#include "context_prompts.h"

// The original handlers retain the active slot, default focus, cancel policy
// and all save/load operations.
typedef void (*StorageDraw)(LanguageMenu *);
static const int *storage_stop_draw, *storage_no_cancel;
static StorageDraw original_storage[18];
static MenuUpdate original_storage_update[18];

typedef struct {
    int (*connected)(void);
    const int *accept, *cancel, *client, *host;
    const int *card, *changed, *slots, *used;
} StorageInput;
static StorageInput storage_input;

static bool storage_local(void) {
    const StorageInput *p=&storage_input;
    return p->connected && p->connected() && !*p->client && !*p->host &&
           *p->accept==0x40 && *p->cancel==0x20;
}

// UpdateMenu records the filtered physical button edges at +0x44.
static bool menu_cancel_conflict(const LanguageMenu *menu, int id) {
    if (menu->accepted!=0x40 || menu->cancelled!=0x20 || *hud_cutscene ||
        hud_menu_id()!=id || !storage_local()) return false;
    uint32_t edge;
    memcpy(&edge,(const unsigned char *)menu+0x44,sizeof edge);
    return edge==0x60;
}

static void storage_update(LanguageMenu *menu, unsigned slot) {
    if (menu_cancel_conflict(menu,1000+(int)slot)) menu->accepted=0;
    original_storage_update[slot](menu);
}

// MenuUpdateNoData checks Select and Back independently. Both paths pop the
// warning and its parent, so a simultaneous edge must reach only one of them.
static void no_data_update(LanguageMenu *menu) { storage_update(menu,5); }

static bool no_data_ready(void) {
    return original_storage[5] && original_storage_update[5] && !*storage_stop_draw &&
           !*hud_cutscene && *menu_alpha && storage_local() && *hud_strings &&
           (*hud_strings)[727] && *(*hud_strings)[727] && strlen((*hud_strings)[727])<108;
}

static void no_data_draw(LanguageMenu *menu) {
    original_storage[5](menu);
    if (hud_menu_id()!=1005 || !ui_controller() || !no_data_ready()) return;
    char line[112];
    if (action_labels(line,sizeof line,*hud_strings,-1,727))
        legend_text(line,0.0f,-0.88f,1.0f,0.31f,0.31f,0.31f,0,255,224,125,*menu_alpha);
}

static bool empty_load_slot(const LanguageMenu *menu) {
    // MenuUpdateLoad reads signed x and first column at +8 and +12.
    // Row 1 is the native Cancel item. Never index past the six-slot array.
    const StorageInput *p=&storage_input;
    if (!p->used || !storage_local() || *p->card!=2 || *p->changed ||
        *p->slots<1 || *p->slots>6) return false;
    int16_t cursor[5];
    memcpy(cursor,(const unsigned char *)menu+8,sizeof cursor);
    int index=cursor[0]-cursor[2];
    return cursor[1]==0 && index>=0 && index<*p->slots &&
           cursor[0]<=cursor[4] && !p->used[index];
}

static void storage_draw(LanguageMenu *menu, unsigned slot) {
    original_storage[slot](menu);
    if (*storage_stop_draw || *hud_cutscene || !*menu_alpha || !ui_controller() ||
        hud_menu_id() != (int)slot + 1000) return;
    char line[112];
    bool show=slot==12 && empty_load_slot(menu)
        ? action_labels(line,sizeof line,*hud_strings,-1,727)
        : storage_legend(line,sizeof line,*hud_strings,(int)slot+1000,*storage_no_cancel!=0);
    if (show)
        legend_text(line, 0.0f, -0.88f, 1.0f, 0.31f, 0.31f, 0.31f, 0, 255, 224, 125, *menu_alpha);
}

static void save_slots_draw(LanguageMenu *m)    { storage_draw(m, 0); }
static void save_confirm_draw(LanguageMenu *m)  { storage_draw(m, 8); }
static void load_slots_draw(LanguageMenu *m)    { storage_draw(m, 12); }
static void load_confirm_draw(LanguageMenu *m)  { storage_draw(m, 13); }
static void save_cancel_draw(LanguageMenu *m)   { storage_draw(m, 16); }
static void load_cancel_draw(LanguageMenu *m)   { storage_draw(m, 17); }
static void save_slots_update(LanguageMenu *m)   { storage_update(m, 0); }
static void save_confirm_update(LanguageMenu *m) { storage_update(m, 8); }
static void load_slots_update(LanguageMenu *m)   { storage_update(m, 12); }
static void load_confirm_update(LanguageMenu *m) { storage_update(m, 13); }
static void save_cancel_update(LanguageMenu *m)  { storage_update(m, 16); }
static void load_cancel_update(LanguageMenu *m)  { storage_update(m, 17); }

static void install_storage_display(so_module *module) {
    // Only the fixed system prefix of MenuInfo. The app-specific rows are
    // appended by MenuInitialise and must never be addressed by these slots.
    static const struct {
        unsigned slot;
        uintptr_t expected;
        StorageDraw wrapper;
        uintptr_t update;
        MenuUpdate input;
    } handlers[] = {
        {0,  0x3f84f4, save_slots_draw,   0x3fa304, save_slots_update},
        {5,  0x3f87bc, no_data_draw,     0x3fa6ac, no_data_update},
        {8,  0x3f93ec, save_confirm_draw, 0x3fab50, save_confirm_update},
        {12, 0x3f9890, load_slots_draw,   0x3faefc, load_slots_update},
        {13, 0x3f99b0, load_confirm_draw, 0x3fb180, load_confirm_update},
        {16, 0x3f9c00, save_cancel_draw,  0x3fb3f4, save_cancel_update},
        {17, 0x3f9e78, load_cancel_draw,  0x3fb450, load_cancel_update},
    };
    MenuEntry *menus = (void *)so_symbol(module, "MenuInfo");
    storage_stop_draw = (void *)so_symbol(module, "MenuStopDraw");
    storage_no_cancel = (void *)so_symbol(module, "Menu_DisableCancel");
    if (!menus || (uintptr_t)menus != module->text_base + 0x6553c8 ||
        !storage_stop_draw || !storage_no_cancel || !menu_alpha ||
        !hud_menu_id || !hud_strings || !hud_cutscene || !legend_text || !ui_controller) return;
    uintptr_t base=module->text_base;
    StorageInput p={
        .connected=(void *)so_symbol(module,"Controller_IsConnected"),
        .accept=(void *)so_symbol(module,"GAMEPAD_MENUSELECT"),
        .cancel=(void *)so_symbol(module,"GAMEPAD_MENUCANCEL"),
        .client=(void *)so_symbol(module,"netclient"),
        .host=(void *)so_symbol(module,"nethost"),
        .card=(void *)so_symbol(module,"saveload_cardtype"),
        .changed=(void *)so_symbol(module,"memcard_cardchanged"),
        .slots=(void *)so_symbol(module,"SAVESLOTS"),
        .used=(void *)so_symbol(module,"saveload_slotused")
    };
    if ((uintptr_t)p.connected==base+0x166948 && p.accept && p.cancel && p.client && p.host &&
        *(const uint32_t *)(base+0x3f5fe4)==0xe580a044) {
        if (!p.card || !p.changed || !p.slots || (uintptr_t)p.used!=base+0x7ff574 ||
            (uintptr_t)menus[12].update!=base+0x3faefc ||
            *(const uint32_t *)(base+0x3fb09c)!=0xe7920100) p.used=NULL;
        storage_input=p;
    }
    for (size_t i = 0; i < sizeof handlers / sizeof handlers[0]; ++i) {
        unsigned slot = handlers[i].slot;
        if (menus[slot].id != 1000 + (int)slot ||
            menus[slot].draw != module->text_base + handlers[i].expected) continue;
        if (slot==5 && (!storage_input.connected || (uintptr_t)menus[slot].update!=base+0x3fa6ac ||
            *(const uint32_t *)(base+0x3fa6b8)!=0xe5900064 ||
            *(const uint32_t *)(base+0x3fa6e0)!=0xebf55664 ||
            *(const uint32_t *)(base+0x3fa6e4)!=0xe5940068 ||
            *(const uint32_t *)(base+0x3fa710)!=0xeaf55658)) continue;
        original_storage[slot] = (StorageDraw)menus[slot].draw;
        menus[slot].draw = (uintptr_t)handlers[i].wrapper;
        if (storage_input.connected && (uintptr_t)menus[slot].update==base+handlers[i].update) {
            original_storage_update[slot]=menus[slot].update;
            menus[slot].update=handlers[i].input;
        }
    }
}
