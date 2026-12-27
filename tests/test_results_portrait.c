#include <stdint.h>
#include <assert.h>
#include <string.h>

typedef struct { uintptr_t text_base; } so_module;
static uintptr_t so_symbol(so_module *m, const char *name) { (void)m; (void)name; return 0; }
static uintptr_t *hud_slot(so_module *m, uintptr_t target) { (void)m; (void)target; return NULL; }
static uintptr_t ui_base;
static unsigned char packet[0x14c];
static const unsigned char *results_packet = packet;
static int menu = 1024, connected = 1, both;
static int is_connected(void) { return connected; }
static int get_menu(void) { return menu; }
static int (*results_connected)(void) = is_connected, (*hud_menu_id)(void) = get_menu;
static int players(void) { return both; }
static int pause_state, cut;
static const int *hud_paused = &pause_state, *hud_cutscene = &cut;
#include "../source/results_portrait.h"

int main(void) {
    so_module unsupported = {0};
    install_results_portrait(&unsupported);
    assert(!native_icon);
    int green = 165, blue = 166, demo = 0, arcade = 0, client = 0, host = 0;
    result_portrait = (ResultPortrait){&green,&blue,&demo,&arcade,&client,&host,players};
    packet[0x9c] = 13;
    packet[0xa4] = packet[0xb2] = 1;
    const uintptr_t site = 0x1754ec;
    assert(result_frame(site,13,165) == 166);
    assert(result_frame(site,14,165) == 165);
    assert(result_frame(site,13,167) == 167);
    assert(result_frame(0x17364c,13,165) == 165);
    assert(result_frame(0x1bd25c,13,165) == 165);
    int *guards[] = {&pause_state,&cut,&demo,&arcade,&client,&host,&both,&green,&blue,&menu,&connected};
    for (unsigned i=0; i<sizeof guards / sizeof *guards; ++i) {
        int old = *guards[i];
        *guards[i] = old ? 0 : 1;
        assert(result_frame(site,13,165) == 165);
        *guards[i] = old;
    }
    for (int i=0; i<8; ++i) {
        packet[0xa4] = i&1;
        packet[0xa5] = (i>>1)&1;
        packet[0xb2] = (i>>2)&1;
        assert(result_frame(site,13,165) == (i==5 ? 166 : 165));
    }
    return 0;
}
