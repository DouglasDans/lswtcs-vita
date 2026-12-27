#include <assert.h>
#include "../source/scene_routes.h"

int main(void) {
    assert(scene_by_name("levels\\Retake_G.GIZ")==scene_by_size(66790));
    assert(scene_by_name("EndorBattle_C.giz")==scene_by_size(31032));
    assert(!scene_by_name("EndorBattle_C.git") && !scene_by_size(0));
    const SceneRoute *r=scene_by_name("NEGOTIATIONS_C.GIZ");
    assert(r && r->bytes==30193);
    unsigned char pack[32]={0};
    assert(!scene_apply(r,r,NULL,pack,sizeof pack));
    assert(!scene_apply(NULL,r,pack,pack,r->bytes));
    assert(!scene_apply(r,r,NULL,pack,r->bytes));
    assert(!scene_prepare(r,NULL));
    assert(!scene_prepare(r,"missing-scenes.dat"));
    unsigned char bad[16]={'D','F','L','T',4,0,0,0,4,0,0,0};
    assert(!scene_unpack(pack,4,bad,12));
    assert(!scene_unpack(pack,4,bad,16));
    assert(!scene_unpack(pack,5,bad,16));
}
