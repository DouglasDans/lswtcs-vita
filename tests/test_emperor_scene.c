#include <assert.h>
#include "../source/scene_routes.h"
#include "../source/object_files.h"

int main(void) {
    const SceneRoute *r=scene_by_name("EmperorFight_A.GIZ");
    assert(r && r==scene_by_size(50923) && !object_file(r->name));
    const SceneExtension *e=r->extension;
    assert(e && e->giz_size==52305 && e->source_size==e->flow_size && e->count==8);
    for (unsigned i=0;i<e->count;i++) {
        assert(e->edits[i].at+2u<=e->flow_size && e->edits[i].remove==2);
        assert(!strcmp(e->edits[i].insert,"10"));
    }
    static unsigned char giz[52342];
    memcpy(giz+51561,"Tube",4);
    giz[51565]=82;giz[51573]=2;
    memcpy(giz+51651,"next",5);
    assert(!e->adjust(giz) && giz[51573]==2);
    memcpy(giz+51614,"tube2",6);
    assert(e->adjust(giz) && giz[51573]==1 && giz[51565]==45);
    assert(!memcmp(giz+51614,"next",5) && !e->adjust(giz));
}
