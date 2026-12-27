#include <assert.h>
#include "mip_reserve.h"
static unsigned calls;
static size_t limit,capacity;
static unsigned char buffer[700000];
static void *grow(void *p,size_t n) {
    assert(p==buffer);
    ++calls;
    if (n>limit) return NULL;
    capacity=n;
    return p;
}
int main(void) {
    assert(!etc1_chain_bytes(0,32) && !etc1_chain_bytes(64,127));
    assert(!etc1_chain_bytes(2048,1) && !etc1_chain_bytes(1,2048));
    assert(etc1_chain_bytes(1,1)==8 && etc1_chain_bytes(4,4)==24);
    assert(etc1_chain_bytes(32,32)==696 && etc1_chain_bytes(1024,1024)==699064);
    limit=sizeof buffer;
    for (unsigned w=1;w<=1024;w*=2) for (unsigned h=1;h<=1024;h*=2) {
        unsigned x=w,y=h,level=0;
        size_t n=0;
        calls=0;
        for (;;) {
            n+=((x+3)/4)*((y+3)/4)*8;
            if (!level) capacity=n;
            else assert(etc1_grow(buffer,capacity,n,level,w,h,grow)==buffer);
            assert(capacity>=n);
            if (x==1 && y==1) break;
            x=x>1?x/2:1;
            y=y>1?y/2:1;
            level++;
        }
        assert(n==etc1_chain_bytes(w,h) && capacity==n && calls==(level!=0));
    }
    limit=640;calls=0;
    assert(etc1_grow(buffer,512,640,1,32,32,grow)==buffer && capacity==640 && calls==2);
    assert(!etc1_grow(buffer,640,672,2,32,32,grow) && calls==3 && capacity==640);
}
