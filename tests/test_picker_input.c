#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include "../source/picker_input.h"

static unsigned char menu[0x268c], gamepad[12], raw[0x8c];
static int calls;
static void update(void) {
    ++calls;
    assert(raw[0x88]==32 && raw[0x80]==96 && gamepad[8]==96);
}
int main(void) {
    unsigned char *ptr=raw;
    memcpy(gamepad,&ptr,sizeof ptr);
    raw[0x80]=raw[0x88]=gamepad[8]=menu[0x44]=96;
    menu[100]=64;menu[104]=32;
    assert(picker_exit_conflict(gamepad,menu,0,0x6000,update));
    assert(calls==1 && raw[0x88]==96);
    assert(!picker_exit_conflict(gamepad,menu,-1,0x6000,update));
    assert(!picker_exit_conflict(gamepad,menu,10,0x6000,update));
    assert(!picker_exit_conflict(gamepad,menu,0,0x4000,update));
    assert(!picker_exit_conflict(gamepad,menu,0,0x2000,update));
    unsigned char *guards[]={raw+0x80,raw+0x88,gamepad+8,menu+0x44,menu+100,menu+104,menu+0xf5};
    for (unsigned i=0;i<sizeof guards/sizeof guards[0];++i) {
        *guards[i]^=1;
        assert(!picker_exit_conflict(gamepad,menu,0,0x6000,update));
        *guards[i]^=1;
    }
    assert(calls==1);
    return 0;
}
