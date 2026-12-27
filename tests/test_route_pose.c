#include <assert.h>
#include "../source/route_pack.h"

int main(void) {
    unsigned char raw[256]={0}, out[256]={0};
    // The third node is removed. Two records previously pointing to two
    // different lost edges need both a surviving edge and their new pose.
    raw[24]=3; raw[26]=3;
    raw[29]=1;
    raw[50]=0; raw[51]=2;
    raw[72]=1; raw[73]=2;
    raw[94+28]=2; raw[94+38]=1;
    raw[138+28]=2; raw[138+38]=2;
    raw[231]=1; raw[233]=2; raw[235]=37;
    RouteByte pose[]={{146,37,93},{0}};
    RouteProfile p={.nodes=2,.unnamed=255,.matrix=222,.target_graph=147,
                    .refs={231,233},.redirects={{1,0},{2,0}},.corrections=pose};
    assert(project_route(&p,raw,236,out));
    assert(!out[142] && !out[144] && out[146]==93 && raw[235]==37);
    pose[0].before=0;
    assert(!project_route(&p,raw,236,out));
    pose[0].at=147;
    assert(!project_route(&p,raw,236,out));
    p.corrections=NULL;
    p.redirects[1].to=1;
    assert(!project_route(&p,raw,236,out));
    p.redirects[1].to=0;
    p.redirects[1].from=1;
    assert(!project_route(&p,raw,236,out));
}
