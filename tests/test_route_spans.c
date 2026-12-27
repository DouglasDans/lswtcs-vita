#include <assert.h>
#include "../source/route_pack.h"

int main(void) {
    unsigned char raw[130]={0}, out[130]={0};
    raw[24]=3;
    raw[28]=9;
    raw[68]=7;
    raw[108]=1;
    raw[111]=2;
    raw[119]=255;
    raw[120]=5;
    RouteSpan parts[]={{0,28},{68,40},{28,40}};
    RouteByte changes[]={{24,3,2},{114,5,6},{0}};
    RouteProfile p={.nodes=2,.matrix=108,.target_graph=115,.group_cuts={119},
                    .spans=parts,.span_count=3,.corrections=changes};
    assert(project_route(&p,raw,121,out));
    assert(out[24]==2 && out[28]==7 && out[68]==9 && out[108]==1 &&
           out[110]==2 && out[114]==6 && raw[120]==5);
    raw[119]=0;
    assert(!project_route(&p,raw,121,out));
    raw[119]=255;
    parts[1].at=69;
    assert(!project_route(&p,raw,121,out));
    parts[1].at=68;
    parts[2].length=49;
    assert(!project_route(&p,raw,121,out));
    p.span_count=16;
    assert(!project_route(&p,raw,121,out));
}
