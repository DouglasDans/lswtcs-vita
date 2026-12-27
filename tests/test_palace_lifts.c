#include <assert.h>
#include "../source/scene_routes.h"

int main(void) {
    const SceneRoute *r=scene_by_name("Levels\\Rescue_C.GIZ");
    assert(r && scene_by_size(54085)==r && r->extension==&palace_lifts);
    assert(!restore_palace_lifts(NULL));
    static unsigned char wrong[27790];
    assert(!restore_palace_lifts(wrong));
    // Exit 1 moves from node 2 to the front of node 3's adjacency list.
    unsigned char src[294]={0},out[294]={0};
    src[24]=4;src[26]=3;
    src[29]=1;src[51]=2;src[72]=3;
    src[94+28]=3;src[94+38]=1;src[94+40]=2;
    src[142+28]=1;
    src[186+28]=1;src[186+36]=1;
    src[230+28]=1;src[230+36]=2;
    memset(src+274,255,16);
    src[274+12]=0;
    RouteProfile p={.nodes=4,.unnamed=255,.matrix=274,.target_graph=290,.relink={1,2,3}};
    assert(project_route(&p,src,sizeof src,out));
    assert(out[51]==3 && out[186+28]==0 && out[226+28]==2);
    assert(out[226+36]==1 && out[226+38]==2);
    assert(out[270+12]==1 && out[270+13]==255);
    src[274+8]=0;
    assert(!project_route(&p,src,sizeof src,out));
    src[274+8]=255;
    p.relink.to=4;
    assert(!project_route(&p,src,sizeof src,out));
    p.relink.to=3;src[51]=3;
    assert(!project_route(&p,src,sizeof src,out));
}
