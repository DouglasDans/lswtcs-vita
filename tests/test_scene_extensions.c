#include <assert.h>
#include "../source/scene_routes.h"

int main(void) {
    const SceneRoute *pit=scene_by_name("Levels\\SARLACCPIT_A.GIZ");
    const SceneRoute *tower=scene_by_name("vader_c.giz");
    const SceneRoute *hangar=scene_by_name("deathstarescape_c.giz");
    assert(pit && tower && hangar && scene_by_size(47187)==hangar);
    assert(pit->extension && pit->extension->giz_size==47124 && !pit->extension->flow);
    assert(tower->extension && tower->extension->flow_size==2724);
    assert(hangar->extension && hangar->extension->giz_size==19969);
    assert(!scene_prepare(hangar,"missing.dat"));
    static unsigned char bytes[47124];
    assert(!pit->extension->adjust(bytes));
    assert(!hangar->extension->adjust(bytes));
    assert(!scene_by_name("deathstarescape_c.git"));
    assert(!scene_by_name("new_vader_c.giz"));
}
