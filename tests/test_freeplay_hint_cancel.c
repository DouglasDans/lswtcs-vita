#include <assert.h>
#include <stdint.h>
#include <string.h>
typedef struct { uintptr_t text_base; } so_module;
static uintptr_t so_symbol(so_module *m, const char *key) { (void)m; (void)key; return 0; }
static uintptr_t *hud_slot(so_module *m, uintptr_t addr) { (void)m; (void)addr; return NULL; }
#include "../source/freeplay_hint_cancel.h"

static int column, connected=1, menu=-1, freeplay=1, paused, cutscene;
static unsigned fades, clears, loads;
static int eligible(unsigned char *row) { assert(row); return 1; }
static int controller(void) { return connected; }
static int current_menu(void) { return menu; }
static void cancel(void) { ++fades; }
static void clear(void) { ++clears; }
static void load(void) { ++loads; }

int main(void) {
    unsigned char rows[55*36]={0}, actor[0x1100]={0}, pad[64]={0};
    unsigned char *player=actor, *free_row=rows+HINT_FREE_ROW;
    unsigned char *registered=rows,*active=free_row,*controls=pad;
    so_module missing={0};
    assert(!install_freeplay_hint_cancel(&missing));
    portrait_hints=(PortraitHints){rows,eligible,controller,&column,NULL};
    toggle_hint=(ToggleHint){.player=&player,.registered=&registered,.active=&active,
        .freeplay=&freeplay,.paused=&paused,.cutscene=&cutscene,.menu=current_menu,
        .cancel=cancel,.clear=clear,.load=load};
    actor[0x1fc]=128;
    actor[0x1084]=2;
    memcpy(actor+0xca0,&controls,sizeof controls);
    pad[8]=4;
    assert(toggle_attempt(0x4800a4,actor,2,1));
    assert(!toggle_attempt(0x4800a0,actor,2,1));
    assert(!toggle_attempt(0x4800a4,actor,3,1));
    assert(!toggle_attempt(0x4800a4,NULL,2,1));
    pad[8]=8;
    assert(toggle_attempt(0x4800a4,actor,2,1));
    pad[8]=12;
    assert(!toggle_attempt(0x4800a4,actor,2,1));
    pad[8]=0x10;
    assert(!toggle_attempt(0x4800a4,actor,2,1));
    // A repeat has no new shoulder edge. A simultaneous L+R press
    // can therefore lead to a valid first swap after releasing one side.
    for (unsigned side=1;side<=8;side<<=1) {
        pad[4]=side;
        pad[8]=0;
        assert(toggle_attempt(0x4800a4,actor,2,1));
        pad[8]=0x10;
        assert(toggle_attempt(0x4800a4,actor,2,1));
        pad[4]=0x0f;
        pad[8]=side;
        assert(toggle_attempt(0x4800a4,actor,2,1));
    }
    pad[8]=0;
    assert(!toggle_attempt(0x4800a4,actor,2,1));
    pad[4]=4;
    pad[8]=6;
    assert(!toggle_attempt(0x4800a4,actor,2,1));
    pad[4]=0;
    pad[8]=4;
    for (int i=0;i<6;i++) {
        int *values[]={&column,&connected,&menu,&freeplay,&paused,&cutscene};
        int old=*values[i]; *values[i]=!old;
        assert(!toggle_attempt(0x4800a4,actor,2,1));
        *values[i]=old;
    }
    assert(automatic_portrait_hint(free_row));
    toggle_finished(actor,2,1,0);
    toggle_finished(actor,2,1,1);
    assert(automatic_portrait_hint(free_row));
    actor[0x1084]=1;
    toggle_finished(actor,2,1,1);
    assert(!fades && !automatic_portrait_hint(free_row));
    assert(automatic_portrait_hint(rows+HINT_STORY_ROW));
    connected=0;
    assert(automatic_portrait_hint(free_row));
    connected=1;
    freeplay_load();
    assert(loads==1 && automatic_portrait_hint(free_row));
    toggle_finished(actor,2,1,1);
    freeplay_clear();
    assert(clears==1 && automatic_portrait_hint(free_row));
    free_row[4]=0x48;
    active=rows+HINT_STORY_ROW;
    toggle_finished(actor,2,1,1);
    assert(!fades);
    active=free_row;
    toggle_finished(actor,2,1,1);
    assert(fades==1 && !free_row[28] && free_row[4]==0x48);
    return 0;
}
