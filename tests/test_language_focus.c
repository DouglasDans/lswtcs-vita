#include <assert.h>
#include "../source/language_focus.h"

int main(void) {
    unsigned char menu[108]={0};
    menu[18]=5;
    for (int i=0;i<6;++i) {
        int next=(i+1)%6;
        assert(language_sync_focus(menu,6,i,next));
        assert(menu[10]==next && !menu[11]);
    }
    assert(!language_sync_focus(menu,6,0,-1));
    assert(!language_sync_focus(menu,6,0,6));
    assert(!language_sync_focus(menu,6,1,2));
    assert(!language_sync_focus(menu,5,0,1));
    assert(!language_sync_focus(menu,0,0,1));
    assert(!language_sync_focus(menu,33,0,1));
    for (int i=0;i<6;++i) {
        menu[8+2*i]^=1;
        assert(!language_sync_focus(menu,6,0,1));
        menu[8+2*i]^=1;
    }
    for (int i=84;i<=88;i+=4) {
        menu[i]=1;
        assert(!language_sync_focus(menu,6,0,1));
        menu[i]=0;
    }
    assert(menu[10]==0 && language_sync_focus(menu,6,0,5));
    assert(menu[10]==5 && !menu[11]);
    return 0;
}
