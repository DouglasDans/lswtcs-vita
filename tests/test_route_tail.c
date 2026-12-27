#include <assert.h>
#include "../source/route_pack.h"

int main(void) {
    // Reuse a binding inside the first actor, skip duplicates, keep the suffix.
    unsigned char raw[52]={0},out[52]={0};
    raw[24]=1;
    memcpy(raw+29,"ABCD1234duplicateTAIL",21);
    RouteSpan parts[]={{29,4},{30,2},{33,4},{46,4}};
    RouteProfile p={.nodes=1,.matrix=28,.target_graph=43,
                    .spans=(const RouteSpan[]){{0,28}},.span_count=1,
                    .tail_spans=parts,.tail_count=4};
    assert(project_route(&p,raw,sizeof raw,out));
    assert(!memcmp(out+29,"ABCDBC1234TAIL",14));
    assert(!memcmp(raw+29,"ABCD1234duplicateTAIL",21));
    assert(!project_route(&p,raw,49,out));
    parts[1].at=28;
    assert(!project_route(&p,raw,sizeof raw,out));
    parts[1].at=30;
    p.target_graph=42;
    assert(!project_route(&p,raw,sizeof raw,out));
}
