#include "mip_reserve.h"
#include <assert.h>
static unsigned char storage[350000],pixels[128*128*4];
int main(void) {
    RgbaMip m;
    assert(!rgba_mip_layout(&m,256,256,0,256,256));
    assert(!rgba_mip_layout(&m,256,128,1,128,64));
    assert(!rgba_mip_layout(&m,1024,1024,1,512,512));
    assert(!rgba_mip_layout(&m,256,256,2,32,32));
    assert(!rgba_mip_layout(&m,128,128,8,1,1));
    for (unsigned base=128;base<=256;base*=2) {
        memset(storage,0xcd,sizeof storage);
        size_t start=base*base*4;
        int level=1;
        for (unsigned edge=base>>1;edge;edge>>=1,level++) {
            assert(rgba_mip_layout(&m,base,base,level,edge,edge));
            assert(m.offset==start && m.total<sizeof storage);
            for (unsigned i=0;i<edge*edge*4;i++) pixels[i]=(unsigned char)(i+level);
            assert(!rgba_mip_copy(&m,storage,m.total-1,pixels));
            assert(!rgba_mip_copy(&m,storage,m.total,NULL));
            assert(storage[start]==0xcd && rgba_mip_copy(&m,storage,m.total,pixels));
            for (unsigned y=0;y<edge;y++) {
                unsigned char *p=storage+start+y*m.stride;
                assert(!memcmp(p,pixels+y*edge*4,edge*4));
                for (unsigned x=edge;x<8;x++) assert(!memcmp(p+x*4,p+(edge-1)*4,4));
            }
            start+=m.bytes;
            assert(storage[start]==0xcd);
        }
        assert(start==m.total && storage[base*base*4-1]==0xcd);
    }
    return 0;
}
