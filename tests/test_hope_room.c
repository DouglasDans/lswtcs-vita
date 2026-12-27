#include <assert.h>
#include "../source/hope_room.h"

int main(void) {
    unsigned char row[213]={0}, out[213]={0};
    row[93]=32;
    row[98]=0;
    assert(!hope_actor(out,row,180,false));
    assert(!hope_actor(out,row,181,false));
    row[132]=1;
    row[131]=9;
    assert(hope_actor(out,row,181,true));
    assert(out[98]==1 && !out[93] && !out[132] && out[131]==9);
    assert(pack_word(out+145)==0x40c00000 && pack_word(out+161)==0);
    assert(row[93]==32 && row[132]==1 && row[98]==0);
    row[164]=1;
    assert(hope_actor(out,row,213,false));
    assert(out[98]==0 && !out[164] && pack_word(out+177)==0x40c00000);
    assert(!hope_room(row,sizeof row));
}
