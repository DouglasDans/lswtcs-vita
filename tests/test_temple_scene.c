#include <assert.h>
#include "../source/scene_routes.h"
#include "../source/object_files.h"

int main(void) {
    const SceneRoute *r=scene_by_name("levels/Temple_C.GIZ");
    assert(r && scene_by_size(26028)==r && !object_file(r->name));
    assert(r->extension && r->extension->giz_size==22277);
    assert(!restore_temple(NULL));
    static unsigned char data[22277];
    assert(!restore_temple(data));
    const ScriptEdit *changes=r->extension->edits;
    unsigned prev=0,n=r->extension->source_size;
    for (unsigned i=0;i<r->extension->count;i++) {
        assert(changes[i].at>=prev);
        prev=changes[i].at+changes[i].remove;
        assert(prev<=r->extension->source_size);
        n=n-changes[i].remove+strlen(changes[i].insert);
    }
    assert(n==r->extension->flow_size);
    MaulSession session={.flow=73};
    assert(!take_scene_flow(&session,"temple_c.git",r->extension->flow));
    session.applied=true;
    assert(!take_scene_flow(&session,"temple_b.git",r->extension->flow));
    assert(take_scene_flow(&session,"TEMPLE_C.GIT",r->extension->flow)==73);
    assert(!take_scene_flow(&session,"temple_c.git",r->extension->flow));
}
