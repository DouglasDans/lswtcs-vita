#include <assert.h>
#include "../source/object_files.h"

int main(void) {
    unsigned char data[80]={0};
    data[0]=66;data[4]=7;data[8]=2;
    data[44]='m';data[67]='s';
    memcpy(data+70,"Lever",6);
    PickupCoordinate pos={0,1,0x40000000};
    PickupLayout layout={4,2,1,1,&pos};
    assert(!apply_pickups(&layout,data,69));
    pos.index=1;
    assert(!apply_pickups(&layout,data,sizeof data));
    pos.index=0;
    data[67]='m';
    assert(!apply_pickups(&layout,data,sizeof data));
    assert(data[8]==2 && data[0]==66 && !pack_word(data+36));
    data[67]='s';
    assert(apply_pickups(&layout,data,sizeof data));
    assert(data[8]==1 && data[0]==43 && pack_word(data+36)==pos.bits);
    assert(data[44]=='m' && !memcmp(data+47,"Lever",6));
    assert(!apply_pickups(&layout,data,sizeof data));
    assert(object_bytes(object_file("map.giz"))==74986);
    assert(object_bytes(object_file("deathstarrescue_b.giz"))==21939);
    assert(object_bytes(object_file("jedi_b.giz"))==21606);
}
