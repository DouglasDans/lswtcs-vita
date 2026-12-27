#include <assert.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>

typedef struct { int accepted, cancelled; } LanguageMenu;
typedef void (*MenuUpdate)(LanguageMenu *);
typedef MenuUpdate NativeMenuDraw;
typedef struct { int id; uintptr_t init, draw; MenuUpdate update; } MenuEntry;
typedef struct { uintptr_t text_base; } so_module;
static uintptr_t so_symbol(so_module *m, const char *s) { (void)m; (void)s; return 0; }
static int (*hud_menu_id)(void), (*ui_controller)(void);
static const int *hud_cutscene;
static const unsigned char *menu_alpha;
static char ***hud_strings;
static uintptr_t (*legend_text)(char *, float,float,float,float,float,float,int,int,int,int,int);
#include "../source/editor_controls.h"

static int menu_id = 12, connected = 1, calls, draws, cutscene;
static unsigned char packet[7] = { [4] = 1 }, alpha = 220;
static int modes[2], stop, quit, saved, demo;
static float fade = 1;
static uintptr_t character = 1;
static uint32_t pad[5], observed, tag = 16, special = 32, cancel = 32, action = 128, accept = 64;
static char label[128];
static int menu_number(void) { return menu_id; }
static int controller(void) { return connected; }
static void update(LanguageMenu *menu) {
    assert(menu);
    calls++;
    observed = pad[4];
    pad[4] |= 0x1000;
}
static void draw(LanguageMenu *menu) { assert(menu); draws++; }
static uintptr_t text(char *s,float x,float y,float z,float a,float b,float c,int align,int r,int g,int blue,int opacity) {
    (void)x; (void)y; (void)z; (void)a; (void)b; (void)c; (void)align; (void)r; (void)g; (void)blue;
    assert(opacity == alpha);
    snprintf(label,sizeof label,"%s",s);
    return 0;
}
static LanguageMenu menu;
static void check(uint32_t edge, uint32_t extra, uint32_t expected) {
    int before = calls;
    pad[2] = edge;
    pad[4] = extra;
    editor_update(&menu);
    assert(calls == before + 1 && observed == expected);
    assert(pad[2] == edge && pad[4] == (extra | 0x1000));
}

int main(void) {
    so_module unsupported = {0};
    install_editor_controls(&unsupported);
    assert(!editor_api.update);
    hud_menu_id = menu_number;
    ui_controller = controller;
    hud_cutscene = &cutscene;
    menu_alpha = &alpha;
    legend_text = text;
    char *strings[729] = { [333]="Edit Name", [709]="Exit", [725]="Accept", [728]="Cancel" };
    char **table = strings;
    hud_strings = &table;
    editor_api = (EditorBindings){
        .update=update, .draw=draw, .packet=packet, .pad=pad, .mode=modes, .fade=&fade,
        .stop=&stop, .quit=&quit, .saved=&saved, .demo=&demo, .character=&character,
        .tag=&tag, .special=&special, .cancel=&cancel, .action=&action, .accept=&accept
    };
    check(16,0,32);
    check(16,16,48);
    check(0,0,0);
    check(32,0,0);
    check(64,0,0);
    check(128,0,0);
    check(16|32,0,0);
    check(16,4096,4096);
    editor_draw(&menu);
    assert(draws == 1 && strstr(label,"Edit Name") && strstr(label,"Exit"));
    packet[6]=1;
    modes[1]=2;
    check(16,0,32);
    modes[1]=1;
    check(16,0,0);
    check(32,0,0);
    check(64,0,0);
    editor_draw(&menu);
    assert(draws == 2 && strstr(label,"Accept") && strstr(label,"Cancel"));
    modes[1]=0;
#define REJECT(field, value, restore) do { field=value; check(16,0,0); field=restore; } while (0)
    REJECT(modes[0],1,0);
    REJECT(modes[1],-1,0);
    REJECT(packet[6],2,1);
    REJECT(packet[5],1,0);
    REJECT(packet[4],0,1);
    REJECT(stop,1,0);
    REJECT(quit,1,0);
    REJECT(saved,1,0);
    REJECT(demo,1,0);
    REJECT(cutscene,1,0);
    REJECT(character,0,1);
    REJECT(fade,0,1);
    REJECT(menu.accepted,1,0);
    REJECT(menu.cancelled,1,0);
    REJECT(connected,0,1);
    REJECT(menu_id,17,12);
    REJECT(cancel,16,32);
    REJECT(tag,32,16);
    REJECT(action,16,128);
    REJECT(special,16,32);
    REJECT(accept,16,64);
    label[0]=0;
    table[333]=NULL;
    editor_draw(&menu);
    assert(draws == 3 && !*label);
    table[333]="Edit Name";
    demo=1;
    editor_draw(&menu);
    assert(draws == 4 && !*label);
    return 0;
}
