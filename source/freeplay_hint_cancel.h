#pragma once
#include "portrait_hints.h"

typedef struct {
    uintptr_t base;
    unsigned char **player, **registered, **active;
    const int *freeplay, *paused, *cutscene;
    int (*menu)(void);
    int (*change)(unsigned char *,int,int,int);
    void (*cancel)(void), (*clear)(void), (*load)(void);
} ToggleHint;
static ToggleHint toggle_hint;

static inline int toggle_actor_id(const unsigned char *actor) {
    int16_t id;
    memcpy(&id,actor+0x1084,sizeof id);
    return id;
}

// Player_ToggleCharacter calls Hint_SetComplete(-1) even on a failed swap.
// Watch only the physical shoulder path at its NewPlayerCharacter call site.
static inline bool toggle_attempt(uintptr_t caller,unsigned char *actor,int previous,int mode) {
    const ToggleHint *t=&toggle_hint;
    if (caller!=0x4800a4 || !actor || mode!=1 || actor!=*t->player ||
        !*t->freeplay || *t->paused || *t->cutscene || *portrait_hints.column ||
        *t->registered!=portrait_hints.rows || !portrait_hints.connected() || t->menu()!=-1 ||
        !(actor[0x1fc]&0x80) || toggle_actor_id(actor)!=previous) return false;
    const unsigned char *pad;
    memcpy(&pad,actor+0xca0,sizeof pad);
    if (!pad) return false;
    // Player_ToggleCharacter checks edges first, then repeats a held
    // direction (0x47fa58..0x47fb20). The game owns the repeat timer.
    unsigned shoulders=pad[8]&0x0f;
    if (!shoulders) shoulders=pad[4]&0x0f;
    return !!(shoulders&0x05) != !!(shoulders&0x0a);
}

static inline void toggle_finished(unsigned char *actor,int previous,int next,int changed) {
    const ToggleHint *t=&toggle_hint;
    if (changed!=1 || previous==next || next<0 || actor!=*t->player ||
        toggle_actor_id(actor)!=next || *t->registered!=portrait_hints.rows) return;
    atomic_store_explicit(&freeplay_switched,true,memory_order_relaxed);
    unsigned char *row=portrait_hints.rows+HINT_FREE_ROW;
    if (*t->active==row && (row[4]&0x40)) t->cancel();
}

static __attribute__((noinline)) int freeplay_character(unsigned char *actor,int next,int previous,int mode) {
    uintptr_t caller=(uintptr_t)__builtin_return_address(0)-toggle_hint.base;
    bool watch=toggle_attempt(caller,actor,previous,mode);
    int result=toggle_hint.change(actor,next,previous,mode);
    if (watch) toggle_finished(actor,previous,next,result);
    return result;
}

static void freeplay_clear(void) {
    atomic_store_explicit(&freeplay_switched,false,memory_order_relaxed);
    toggle_hint.clear();
}

static void freeplay_load(void) {
    atomic_store_explicit(&freeplay_switched,false,memory_order_relaxed);
    toggle_hint.load();
}

static bool install_freeplay_hint_cancel(so_module *module) {
    uintptr_t base=module->text_base;
    if (!base || (uintptr_t)portrait_hints.rows!=base+0x652b84 ||
        !portrait_hints.connected || !portrait_hints.column) return false;
    uintptr_t sys=so_symbol(module,"hintsys");
    uintptr_t change=so_symbol(module,"_Z18NewPlayerCharacterP12GameObject_siii");
    uintptr_t clear=so_symbol(module,"_Z27Hint_ClearHintsAndDoneFlagsv");
    uintptr_t load=so_symbol(module,"_Z21Hint_LoadAllGameStatev");
    uintptr_t cancel=so_symbol(module,"_Z18Hint_CancelCurrentv");
    uintptr_t player=so_symbol(module,"Player"), freeplay=so_symbol(module,"FreePlay");
    uintptr_t menu=so_symbol(module,"_Z9GetMenuIDv");
    uintptr_t paused=so_symbol(module,"Paused"), cutscene=so_symbol(module,"CUTSTOPGAME");
    if (sys!=base+0x83d214 || change!=base+0x17cd74 || clear!=base+0x4f0254 ||
        load!=base+0x4f0938 || cancel!=base+0x4f0028 || menu!=base+0x49fafc ||
        player!=base+0x804ae8 || freeplay!=base+0x81181c || paused!=base+0x8118a4 ||
        cutscene!=base+0x82a494 || *(const uint32_t *)(base+0x4800a0)!=0xebf34b49) return false;
    uintptr_t *a=hud_slot(module,change), *b=hud_slot(module,clear), *c=hud_slot(module,load);
    if (!a || !b || !c) return false;
    toggle_hint=(ToggleHint){base,(void *)player,(void *)(sys+4),(void *)(sys+8),
        (void *)freeplay,(void *)paused,(void *)cutscene,(void *)menu,(void *)change,
        (void *)cancel,(void *)clear,(void *)load};
    *a=(uintptr_t)freeplay_character;
    *b=(uintptr_t)freeplay_clear;
    *c=(uintptr_t)freeplay_load;
    return true;
}
