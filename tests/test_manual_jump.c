#include <assert.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
typedef struct {uintptr_t text_base;} so_module;
static int connected, calls;
static int detect(void){return connected;}
static void native(void *a,void *b){assert(a && b);++calls;}
static uintptr_t so_symbol(so_module *m,const char *n){
    (void)m;
    if (!strcmp(n,"Controller_IsConnected")) return (uintptr_t)detect;
    return 0;
}
static uintptr_t *hud_slot(so_module *m,uintptr_t t){(void)m;(void)t;return NULL;}
#include "../source/manual_jump.h"
int main(void) {
    so_module module={0};
    install_manual_jump(&module);
    assert(!jump_gap_native && !jump_stuck_native);
    jump_controller=detect;
    jump_gap_native=native;
    jump_stuck_native=native;
    connected=1;
    jump_gap(&connected,&calls); jump_stuck(&connected,&calls);
    assert(!calls);
    connected=0;
    jump_gap(&connected,&calls); jump_stuck(&connected,&calls);
    assert(calls==2);
}
