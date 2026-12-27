#include <assert.h>
#include "../source/route_pack.h"

int main(void) {
    static unsigned char src[70016], out[70016];
    src[24]=2;
    src[70000]=7; src[70003]=9;
    RouteSpan prefix[]={{0,28}};
    RouteStride rows[]={{32,65504,1,0},{70000,2,2,3}};
    RouteByte deltas[]={{65538,9,4},{0}};
    RouteProfile p={.nodes=2,.matrix=28,.target_graph=65540,
                    .spans=prefix,.span_count=1,.rows=rows,.row_count=2,.corrections=deltas};
    assert(project_route(&p,src,sizeof src,out));
    assert(out[65536]==7 && out[65538]==4 && src[70003]==9);
    rows[1].stride=16;
    assert(!project_route(&p,src,sizeof src,out));
    rows[1].at=UINT32_MAX;
    assert(!project_route(&p,src,sizeof src,out));
    rows[1].at=70000; rows[1].stride=3; rows[1].count=3;
    assert(!project_route(&p,src,sizeof src,out));
}
