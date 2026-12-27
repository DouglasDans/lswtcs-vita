#include <assert.h>
#include "../source/route_pack.h"

int main(void) {
    // Two named nodes, one link and a two-by-two matrix. Labels can be
    // removed independently of the number of retained nodes.
    unsigned char src[146]={0},dest[146]={0};
    src[24]=2;src[26]=1;src[29]=1;
    src[50]=src[96]=2;
    src[54]='a';src[100]='b';
    src[80]=src[126]=1;
    src[142]=src[145]=255;
    RouteProfile p={.nodes=2,.matrix=142,.target_graph=146,.unnamed=255};
    assert(project_route(&p,src,sizeof src,dest));
    assert(!memcmp(src,dest,sizeof src));
    p.remove_names=3;
    assert(!project_route(&p,src,sizeof src,dest));
    p.target_graph=142;
    assert(project_route(&p,src,sizeof src,dest));
    assert(!pack_word(dest+50) && !pack_word(dest+94));
    assert(dest[78]==1 && dest[122]==1);
    assert(!memcmp(dest+138,src+142,4));
    assert(src[54]=='a' && src[100]=='b');
}
