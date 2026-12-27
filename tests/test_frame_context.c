#include <assert.h>
#include "../source/frame_context.h"

int main(void) {
    FrameContext c={0};
    assert(!frame_scene(&c,NULL,0));
    assert(!frame_scene(&c,"ux0:/data/unknown.bin",1));
    assert(!frame_scene(&c,".giz",2));
    assert(!frame_scene(&c,"../invalid\nname.giz",3));
    assert(frame_scene(&c,"Levels\\Episode_I\\Escape_A\\ESCAPE_A.GIZ",4));
    assert(!strcmp(c.recent[0].area,"ESCAPE_A"));
    for (unsigned i=5;i<9;++i) assert(frame_scene(&c,"levels/escape_b.giz",i));
    assert(c.recent[0].at==8 && c.recent[3].at==5);
    assert(!strcmp(c.recent[0].area,"escape_b"));
    assert(!frame_scene(&c,"1234567890123456789012345678.giz",9));
    assert(c.recent[0].at==8);
}
