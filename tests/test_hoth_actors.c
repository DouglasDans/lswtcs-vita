#include <assert.h>
#include "../source/hoth_actors.h"

int main(void) {
    unsigned char pack[22897]={0x7a,0x56,0x34,0x12,9,0,0,0,0x71,0x59};
    assert(!hoth_actor_pack(NULL,0,true));
    assert(!hoth_actor_pack(pack,23,true));
    assert(!hoth_actor_pack(pack,sizeof pack-1,true));
    assert(!hoth_actor_pack(pack,sizeof pack,false));
    assert(!hoth_actor_pack(pack,sizeof pack,true));

    // The group and tier flags must always be accepted or rejected together.
    unsigned char sample[]={1,2,3,32,4};
    const HothField fields[]={{1,2},{3,32}};
    assert(!clear_hoth_fields(sample,3,fields,2));
    assert(sample[1]==2 && sample[3]==32);
    sample[3]=33;
    assert(!clear_hoth_fields(sample,sizeof sample,fields,2));
    assert(sample[1]==2 && sample[3]==33);
    sample[3]=32;
    assert(clear_hoth_fields(sample,sizeof sample,fields,2));
    assert(!memcmp(sample,(unsigned char[]){1,0,3,0,4},sizeof sample));
    assert(!clear_hoth_fields(sample,sizeof sample,fields,2));
    return 0;
}
