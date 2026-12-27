#include <assert.h>
#include "../source/bridge_route.h"
static int opened;
static int borrow(const void *data,int size,int mode) {
    assert(data && !mode && size==(opened?BRIDGE_GIZ:BRIDGE_FLOW));
    return 1024+opened++;
}
static void release(int unused) { (void)unused; assert(0); }

int main(void) {
    static BridgeData d;
    MaulSession s={0};
    assert(!bridge_configure(&d));
    assert(open_scene_pair(&s,d.flow,BRIDGE_FLOW,d.giz,BRIDGE_GIZ,
                            borrow,release)==1025);
    assert(s.flow==1024 && opened==2);
    assert(!bridge_pack(&s,&d,d.pack,BRIDGE_ORIGINAL));
    assert(!take_scene_flow(&s,"deathstarescape_b.git","deathstarescape_b.git"));
    s.applied=true;
    assert(!take_scene_flow(&s,"maul_b.git","deathstarescape_b.git"));
    assert(take_scene_flow(&s,"DeathStarEscape_B.git","deathstarescape_b.git")==1024);
    assert(!s.flow && !s.applied);
}
