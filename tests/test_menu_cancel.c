#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

typedef struct {
    unsigned char reserved[68];
    uint32_t edge;
    unsigned char unused[28];
    int accepted, cancelled;
} LanguageMenu;
_Static_assert(offsetof(LanguageMenu,accepted)==100,"menu ABI");
typedef void (*MenuUpdate)(LanguageMenu *);
typedef struct { int id; uintptr_t init, draw; MenuUpdate update; } MenuEntry;
typedef struct { uintptr_t text_base; } so_module;
static uintptr_t so_symbol(so_module *m, const char *name) { (void)m; (void)name; return 0; }
static int id, cut, connected=1, online, accept=64, cancel=32;
static int current(void) { return id; }
static int controller(void) { return connected; }
static int *hud_cutscene=&cut, (*hud_menu_id)(void)=current, (*ui_controller)(void)=controller;
static unsigned char *menu_alpha;
static char ***hud_strings;
static uintptr_t (*legend_text)(char *,float,float,float,float,float,float,int,int,int,int,int);
#include "../source/storage_display.h"
#include "../source/menu_cancel.h"

static uint32_t pad[5], seen_pad;
static unsigned char packet[10]={[4]=1};
static int calls, seen_accept, seen_cancel;
static void original(LanguageMenu *menu) {
    ++calls;
    seen_accept=menu->accepted;
    seen_cancel=menu->cancelled;
    seen_pad=pad[2];
}

static void check(MenuUpdate update, int x, int o, unsigned edge, int expected, unsigned raw) {
    int before=calls;
    LanguageMenu menu={.edge=edge,.accepted=x,.cancelled=o};
    LanguageMenu prior=menu;
    uint32_t previous=pad[2];
    update(&menu);
    assert(calls==before+1 && seen_accept==expected && seen_cancel==o && seen_pad==raw);
    prior.accepted=expected;
    assert(!memcmp(&prior,&menu,sizeof menu) && pad[2]==previous);
}

int main(void) {
    so_module unsupported={0};
    install_storage_display(&unsupported);
    install_menu_cancel(&unsupported,NULL);
    storage_input=(StorageInput){.connected=controller,.accept=&accept,.cancel=&cancel,
                                .client=&online,.host=&online};
    shop_packet=packet; shop_pad=pad;
    static const struct { int menu; MenuUpdate update; } cases[]={
        {3,restart_cancel_update},{5,extras_cancel_update},{6,exit_cancel_update},
        {13,shop_cancel_update},{29,restore_cancel_update},{30,legal_options_cancel_update},
        {31,legal_screen_cancel_update},{35,controls_cancel_update}
    };
    for (unsigned i=0;i<sizeof cases/sizeof cases[0];++i) {
        id=cases[i].menu;
        original_cancel_update[id]=original;
        MenuUpdate update=cases[i].update;
        pad[2]=96;
        check(update,64,32,96,0,id==13 ? 32 : 96);
        check(update,64,0,64,64,96);
        check(update,0,32,32,0,96);
        check(update,64,32,97,64,96);
        check(update,1,32,96,1,96);
        check(update,64,1,96,64,96);
        connected=0;check(update,64,32,96,64,96);connected=1;
        cut=1;check(update,64,32,96,64,96);cut=0;
        online=1;check(update,64,32,96,64,96);online=0;
        accept=16;check(update,64,32,96,64,96);accept=64;
        cancel=16;check(update,64,32,96,64,96);cancel=32;
        id=-1;check(update,64,32,96,64,96);
    }
    id=13;
    packet[5]=1;check(shop_cancel_update,64,32,96,64,96);packet[5]=0;
    packet[4]=0;check(shop_cancel_update,64,32,96,64,96);packet[4]=1;
    pad[2]=64;check(shop_cancel_update,64,32,96,64,64);
    return 0;
}
