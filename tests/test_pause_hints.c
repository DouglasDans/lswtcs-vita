#include <assert.h>
#include "../source/pause_hints.h"

int main(void) {
    unsigned char menu[220]={0};
    float one=1;
    memcpy(menu+4,&one,4);
    menu[18]=3;
    assert(!pause_five_rows(menu));
    assert(pause_choice(2,true,3,64,0,false)==4);
    assert(pause_choice(2,true,4,64,0,false)==PAUSE_IGNORE);
    menu[18]=4;
    assert(pause_five_rows(menu));
    int expected[]={PAUSE_RESUME,2,1,PAUSE_HINTS,4};
    for (int i=0; i<5; ++i) {
        assert(pause_choice(2,true,i,64,0,true)==expected[i]);
        assert(pause_choice(2,true,i,64,32,true)==PAUSE_RESUME);
        assert(pause_choice(2,true,i,0,32,true)==PAUSE_RESUME);
        assert(pause_choice(2,false,i,64,0,true)==PAUSE_NATIVE);
        assert(pause_choice(25,true,i,64,0,true)==PAUSE_NATIVE);
    }
    menu[10]=3;
    assert(pause_hints_ready(menu));
    menu[0xd8]=1;assert(!pause_hints_ready(menu));menu[0xd8]=0;
    memcpy(menu+0x1c,&one,4);assert(!pause_hints_ready(menu));
    memcpy(menu+0x18,&one,4);assert(pause_hints_ready(menu));
    menu[10]=4;assert(!pause_hints_ready(menu));
    return 0;
}
