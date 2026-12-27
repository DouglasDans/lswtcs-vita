#include <assert.h>
#include "../source/route_pack.h"

int main(void) {
    unsigned char raw[256]={0},out[256]={0};
    assert(!route_pack(NULL,0));
    assert(!route_pack(raw,sizeof raw));
    // Three nodes, one edge to an extra node and one retained edge.
    raw[24]=3;raw[26]=2;
    raw[28]=0;raw[29]=2;
    raw[50]=0;raw[51]=1;
    raw[72+4+24]=2;raw[72+4+32+2]=1;
    raw[116+4+24]=1;raw[116+4+32]=1;
    for (int i=0;i<9;++i) raw[200+i]=i;
    raw[209]=1;
    RouteProfile p={.nodes=2,.unnamed=255,.matrix=200,.target_graph=144,.refs={209}};
    assert(project_route(&p,raw,211,out));
    assert(out[24]==2 && out[26]==1 && out[28]==0 && out[29]==1);
    assert(out[50+4+24]==1 && !out[50+4+32] && !out[94+4+32]);
    assert(!memcmp(out+138,"\x00\x01\x03\x04\x00",5));
    assert(raw[209]==1 && raw[24]==3);
    assert(!project_route(&p,raw,210,out)); // short edge field
    raw[209]=0; // A referenced edge must never be dropped.
    assert(!project_route(&p,raw,211,out));
    raw[209]=1;
    assert(!project_route(&p,raw,209,out));
    p.redirects[0].from=1; // the edge still exists, refuse to redirect it
    assert(!project_route(&p,raw,211,out));
    p.redirects[0].from=0;
    raw[72]=255;
    assert(!project_route(&p,raw,211,out));
}
