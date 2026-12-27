#include <assert.h>
#include "../source/vader_route.h"

int main(void) {
    static unsigned char block[4096], copy[4096], pack[7468];
    static VaderRoute state;
    assert(!vader_prepare(&state,block,"ux0:data/does-not-exist"));
    assert(!memcmp(block,copy,sizeof copy));
    uint32_t size=sizeof pack;
    memcpy(pack+8,&size,4);
    assert(!vader_apply(&state,pack,sizeof pack));
    state.ready=true;
    assert(!vader_apply(&state,pack,sizeof pack-1));
    assert(!vader_apply(&state,pack,sizeof pack));
    assert(pack_word(pack+24)==0);
    return 0;
}
