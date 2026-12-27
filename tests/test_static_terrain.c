#include <assert.h>
#include <string.h>
#include "../source/static_terrain.h"

int main(void) {
    static unsigned char data[RESCUE_TERRAIN_SIZE];
    assert(!console_terrain(NULL,0));
    assert(!console_terrain(NULL,KAMINO_TERRAIN_SIZE));
    assert(console_terrain(data,1)==1);
    assert(console_terrain(data,RESCUE_TERRAIN_SIZE)==RESCUE_TERRAIN_SIZE);
    kamino_surface(data+16,0);
    float v[24];
    memcpy(v,data+36,sizeof v);
    for (int k=0;k<4;k++) {
        assert(v[6+3*k]>=v[0] && v[6+3*k]<=v[1]);
        assert(v[8+3*k]>=v[4] && v[8+3*k]<=v[5]);
    }
    assert(v[0]<-1.76f && v[1]>1.64f && v[4]<-1.07f && v[5]>1.31f);
    assert(console_terrain(data,KAMINO_TERRAIN_SIZE)==KAMINO_TERRAIN_SIZE);
    assert(!data[15] && !data[16+124]);
}
