#include <assert.h>
#include "../source/object_targets.h"
int main(void) {
    unsigned char sample[32]={0};
    uint16_t sites[]={0,8};
    sample[0]=2; sample[1]=0x10; sample[2]=0x81; sample[3]=0x13;
    assert(!clear_touch_sites(sample,sizeof sample,sites,2,0x13));
    assert(sample[2]==0x81);
    memcpy(sample+8,sample,4);
    assert(!clear_touch_sites(sample,11,sites,2,0x13));
    assert(!clear_touch_sites(sample,sizeof sample,sites,2,0xe3));
    assert(clear_touch_sites(sample,sizeof sample,sites,2,0x13));
    assert(sample[2]==0xc1 && sample[10]==0xc1);
    assert(sample[3]==0x13 && sample[11]==0x13);
    assert(!clear_touch_sites(sample,sizeof sample,sites,2,0x13));
    assert(!object_target_image(sample,sizeof sample));
    assert(!object_target_image(NULL,6910112));
}
