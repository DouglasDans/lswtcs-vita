#include <assert.h>
#include "../source/scene_routes.h"

int main(void) {
    const SceneRoute *jabba=scene_by_name("JabbasPalace_A.GIZ");
    const SceneRoute *mos=scene_by_name("MOSEISLEY_A.giz");
    const SceneRoute *swamp=scene_by_name("dagobah_e.giz");
    assert(mos && swamp && jabba && !mos->bytes && !swamp->bytes && !jabba->bytes);
    assert(!scene_by_size(0) && !scene_prepare(jabba,"missing.dat"));
    assert(!scene_apply(jabba,jabba,(unsigned char *)"",(unsigned char *)"",0));
    assert(!palace_cover(NULL) && !mos_dark_door(NULL) && !swamp_platform(NULL));
    const SceneExtension *e=jabba->extension;
    unsigned length=e->source_size,end=0;
    for (unsigned i=0;i<e->count;i++) {
        ScriptEdit edit=e->edits[i];
        assert(edit.at>=end);
        end=edit.at+edit.remove;
        assert(end<=e->source_size);
        length=length-edit.remove+strlen(edit.insert);
    }
    assert(length==e->flow_size);
    static unsigned char data[33908];
    data[19]=172;data[20]=15;data[2745]=2;
    memcpy(data+2773,"door_6_1",9);
    assert(!mos_dark_door(data) && data[2745]==2);
    memcpy(data+2909,"door_3_1",9);
    data[33883]=77;
    assert(mos_dark_door(data) && data[2745]==3 && data[33907]==77);
    assert(!memcmp(data+2796,data+2932,24));
    assert(!mos_dark_door(data));
}
