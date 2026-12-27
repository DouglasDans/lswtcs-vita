#include <assert.h>
#include "../source/loose_route.h"

int main(void) {
    static unsigned char pack[14443], raw[19607], out[GRIEVOUS_SIZE];
    uint32_t header[]={0x1234567a,7,sizeof pack};
    memcpy(pack,header,sizeof header);
    assert(!grievous_source(pack,sizeof pack-1));
    assert(!grievous_source(pack,sizeof pack));
    assert(!grievous_build(out,pack,raw));
    assert(!grievous_pack(pack,sizeof pack,NULL));
    assert(!grievous_pack(NULL,0,NULL));
    assert(pack_word(pack+4)==7 && pack_word(pack+8)==sizeof pack);
}
