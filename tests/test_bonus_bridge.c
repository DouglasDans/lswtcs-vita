#include <assert.h>
#include "../source/scene_routes.h"
#include "../source/bonus_bridge.h"

int main(void) {
    float normal[]={0.8039522171f,0.5946938992f,0.f};
    bridge_local(normal,true);
    assert(normal[0]>.99999f && normal[0]<1.00001f && normal[1]>-0.00001f && normal[1]<0.00001f);
    static unsigned char terrain[BONUS_TERRAIN_SIZE];
    assert(!bridge_terrain(terrain,sizeof terrain-1));
    assert(!bridge_terrain(terrain,sizeof terrain));
    assert(!terrain[299260+16]);
    const SceneRoute *r=scene_by_name("Levels\\NB_KASHYYYK_A.GIZ");
    assert(r && scene_by_size(10209)==r && r->extension==&bonus_bridge_files);
    static unsigned char giz[13569];
    memcpy(giz+127,"bridge_2b",10);
    giz[143]=8;
    memcpy(giz+13062,"ZipUp",5);
    giz[13067]=194;
    giz[13075]=3;
    memcpy(giz+13079,"zipup1",7);
    memcpy(giz+13141,"zipup2",7);
    memcpy(giz+13265,"tail",5);
    giz[13568]=37;
    assert(!restore_bonus_bridge(NULL) && !restore_bonus_bridge(giz));
    assert(giz[143]==8 && giz[13075]==3);
    memcpy(giz+13203,"zipup3",7);
    assert(restore_bonus_bridge(giz));
    assert(giz[143]==128 && giz[13075]==1 && giz[13067]==70);
    assert(!memcmp(giz+13079,"zipup1",7) && !memcmp(giz+13141,"tail",5));
    assert(giz[r->extension->giz_size-1]==37 && !restore_bonus_bridge(giz));
}
