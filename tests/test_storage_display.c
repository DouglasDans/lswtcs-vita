// Exercise the display binding without opening a device or a save file.
#include <assert.h>
#include <stdint.h>
#include <string.h>

typedef struct { int selected, accepted, cancelled; } LanguageMenu;
typedef void (*MenuUpdate)(LanguageMenu *);
typedef struct { int id; uintptr_t init, draw; MenuUpdate update; } MenuEntry;
typedef struct { uintptr_t text_base; } so_module;

static int stop, blocked, scene, active, controller = 1;
static unsigned char alpha = 201;
static const unsigned char *menu_alpha = &alpha;
static const int *hud_cutscene = &scene;
static MenuEntry entries[26];
static char *texts[1805], **table = texts, ***hud_strings = &table;
static unsigned draws, labels;
static char last[112];

static void original_draw(LanguageMenu *m) { assert(m->selected == 3); ++draws; }
static void never_update(LanguageMenu *m) { (void)m; assert(0); }
static int current(void) { return active; }
static int connected(void) { return controller; }
static int (*hud_menu_id)(void) = current, (*ui_controller)(void) = connected;

static uintptr_t so_symbol(so_module *module, const char *name) {
    (void)module;
    if (!strcmp(name,"MenuInfo")) return (uintptr_t)entries;
    if (!strcmp(name,"MenuStopDraw")) return (uintptr_t)&stop;
    if (!strcmp(name,"Menu_DisableCancel")) return (uintptr_t)&blocked;
    return 0;
}
static uintptr_t mock_text(char *s, float x, float y, float z, float sx, float sy, float sz,
                           int flags, int r, int g, int b, int opacity) {
    (void)x; (void)y; (void)z; (void)sx; (void)sy; (void)sz;
    (void)flags; (void)r; (void)g; (void)b;
    assert(opacity == alpha && draws > 0 && strlen(s) < sizeof last);
    strcpy(last, s);
    ++labels;
    return 0;
}
static uintptr_t (*legend_text)(char *,float,float,float,float,float,float,
                                int,int,int,int,int) = mock_text;

#include "../source/storage_display.h"

int main(void) {
    // Resolve the fixture's base at run time, as the loader does. Mach-O
    // cannot encode this large negative offset as a static chained fixup.
    so_module module = {0};
    module.text_base = so_symbol(&module,"MenuInfo") - 0x6553c8;
    const uintptr_t offsets[26] = {
        [0]=0x3f84f4, [8]=0x3f93ec, [12]=0x3f9890, [13]=0x3f99b0,
        [16]=0x3f9c00, [17]=0x3f9e78
    };
    texts[726] = "Select"; texts[727] = "Back";
    for (int i=0;i<26;++i) {
        entries[i].id = 1000+i;
        entries[i].draw = module.text_base + offsets[i];
        entries[i].update = never_update;
    }
    LanguageMenu menu = {3,0,0};
    // Reject a mismatched application before touching any callback.
    ++module.text_base;
    install_storage_display(&module);
    --module.text_base;
    for (int i=0;i<26;++i) assert(entries[i].draw == module.text_base+offsets[i]);
    install_storage_display(&module);
    for (int i=0;i<26;++i) {
        assert(entries[i].update == never_update);
        if (!offsets[i]) {
            assert(entries[i].draw == module.text_base);
            continue;
        }
        assert((uintptr_t)original_storage[i] == module.text_base + offsets[i]);
        original_storage[i] = original_draw;
        active = 1000+i;
        ((StorageDraw)entries[i].draw)(&menu);
        assert(!strcmp(last,"X  Select      O  Back"));
    }
    assert(draws == 6 && labels == 6);
    active=1000; blocked=1; save_slots_draw(&menu);
    assert(!strcmp(last,"X  Select"));
    stop=1; save_slots_draw(&menu); stop=0;
    controller=0; save_slots_draw(&menu); controller=1;
    scene=1; save_slots_draw(&menu); scene=0;
    alpha=0; save_slots_draw(&menu); alpha=201;
    active=1009; save_slots_draw(&menu);
    assert(draws==12 && labels==7);
    assert(menu.selected==3 && !menu.accepted && !menu.cancelled);
}
