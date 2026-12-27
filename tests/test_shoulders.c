#include <assert.h>
#include "../source/console_hints.h"
#include "../source/reimpl/shoulder_art.h"

int main(void) {
    char out[HINT_CAPACITY];
    const char *buttons="[TOGGLELEFT] or [TOGGLERIGHT]";
    face_font_ready=true;
    assert(format_hint(out,buttons,hint_languages) && !strcmp(out,"L or R"));
    atomic_store(&shoulder_font_ready,true);
    assert(format_hint(out,buttons,hint_languages) && !strcmp(out,"\xc2\xb6 or |"));
    face_font_ready=false;
    assert(format_hint(out,buttons,hint_languages) && !strcmp(out,"L or R"));

    static unsigned char rgba[1024*96*4], key[SHOULDER_BYTES];
    assert(!shoulder_source(NULL) && !shoulder_source(rgba));
    for (int y=6;y<38;++y) for (int x=396;x<=414;++x)
        memset(rgba+4*(y*1024+x),255,4);
    draw_shoulder(key,rgba,true);
    assert(key[3]==0 && key[SHOULDER_BYTES-1]==0);
    assert(key[4*(23*SHOULDER_WIDTH+28)]>230);
    draw_shoulder(key,rgba,false);
    assert(key[4*(23*SHOULDER_WIDTH+28)]<128);
}
