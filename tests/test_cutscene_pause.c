#include <assert.h>
#include "../source/cutscene_pause.h"

int main(void) {
    for (int menu=-1;menu<=35;++menu)
        for (unsigned mask=0;mask<16;++mask) {
            bool solo=mask&1, paused=mask&2, cut=mask&4, alternate=mask&8;
            assert(cutscene_resume(menu,solo,paused,cut,32,32)==
                   (menu==27 && (mask&7)==7));
            assert(cutscene_start("II",menu,solo,paused,cut,alternate,0x800)==
                   (menu==-1 && mask==5));
        }
    assert(!cutscene_resume(27,true,true,true,0,32));
    assert(!cutscene_resume(27,true,true,true,1,32));
    assert(!cutscene_resume(27,true,true,true,32,16));
    assert(!cutscene_start(">",-1,true,false,true,false,0x800));
    assert(!cutscene_start("<<",-1,true,false,true,false,0x800));
    assert(!cutscene_start(NULL,-1,true,false,true,false,0x800));
    assert(!cutscene_start("II",-1,true,false,true,false,0x40));
    return 0;
}
