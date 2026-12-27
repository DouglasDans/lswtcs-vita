#include <assert.h>
#include "../source/object_files.h"

int main(void) {
    unsigned char data[SPEEDER_OBJECT_BYTES]={0};
    const unsigned offsets[]={26643,26929,27358,63103,63385,63808};
    uint32_t before=0x3f999999;
    for (unsigned i=0;i<6;i++) memcpy(data+offsets[i],&before,4);
    assert(!speeder_minikits(NULL,sizeof data));
    assert(!speeder_minikits(data,sizeof data-1));
    data[63808]^=1;
    assert(!speeder_minikits(data,sizeof data));
    assert(pack_word(data+26643)==before);
    data[63808]^=1;
    data[30128]=0x84;
    assert(speeder_minikits(data,sizeof data));
    assert(data[30128]==0x84);
    for (unsigned i=0;i<6;i++)
        assert(pack_word(data+offsets[i])==(i<3?0x3f800000u:0x3f266666u));
    assert(!speeder_minikits(data,sizeof data));
    const ObjectFile *speeder=object_file("SPEEDERCHASE_A.GIZ");
    assert(speeder && speeder->bytes==SPEEDER_OBJECT_BYTES);
    assert(!read_objects(speeder,NULL));
    assert(!object_file("notdagobah_b.giz") && !object_file(NULL));
    for (unsigned i=0;i<OBJECT_FILE_COUNT;i++) {
        const ObjectFile *o=object_files+i;
        assert(object_file(o->name)==o);
        for (const RouteByte *p=o->edits;p && p->at;p++)
            assert(p->at<o->bytes && p->before!=p->after);
    }
    assert(!read_objects(speeder,"missing.dat"));
}
