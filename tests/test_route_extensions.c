#include <assert.h>
#include "../source/route_pack.h"

int main(void) {
    unsigned char raw[80]={0}, out[80]={0};
    raw[24]=4;
    for (int i=0;i<16;++i) raw[28+i]=i;
    raw[44]=33; raw[45]=44;
    RouteSpan spans[]={{0,28}}, tail[]={{45,1},{44,2}};
    RouteProfile p={.nodes=3,.matrix=28,.target_graph=40,.duplicate=1,
                    .span_count=1,.spans=spans,.tail_count=2,.tail_spans=tail};
    assert(project_route(&p,raw,46,out));
    assert(!memcmp(out+28,(unsigned char[]){0,1,1,4,5,5,4,5,5,44,33,44},12));
    tail[0].at=43;
    assert(!project_route(&p,raw,46,out));
    tail[0].at=46;
    assert(!project_route(&p,raw,46,out));
    tail[0].at=45;
    p.target_graph=39;
    assert(!project_route(&p,raw,46,out));
    p.target_graph=40;
    p.duplicate=3;
    assert(!project_route(&p,raw,46,out));

    unsigned char in[96]={0}, copy[96]={0};
    in[28]=84; in[32]=6;
    memcpy(in+84,"abcdef",6);
    RouteExtra extra={.item=1,.size=4,.edits={{1,2,""}}};
    assert(route_extra(copy,in,96,1,&extra));
    assert(!memcmp(copy+84,"adef",4) && pack_word(copy+32)==4);
    extra.item=2;
    assert(!route_extra(copy,in,96,1,&extra));
    extra.item=1; in[28]=94;
    assert(!route_extra(copy,in,96,1,&extra));
}
