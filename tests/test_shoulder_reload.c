#include <assert.h>
#include "../source/console_hints.h"

int main(void) {
    char plain[HINT_CAPACITY],pending[HINT_CAPACITY];
    const char *src="[TOGGLELEFT] or [TOGGLERIGHT]";
    face_font_ready=true;
    assert(format_hint(plain,src,hint_languages) && !strcmp(plain,"L or R"));
    deferred_shoulders=true;
    assert(format_hint(pending,src,hint_languages) && !strcmp(pending,"\xc2\xb6 or |"));
    for (int i=0;i<4;++i) {
        bool uploaded=(i&1)!=0;
        atomic_store(&shoulder_font_ready,uploaded);
        uint16_t line[]={2,32,4,1,0,1};
        resolve_shoulders(line);
        assert(line[0]==(uploaded?2:'L') && line[3]==(uploaded?1:'R'));
        assert(line[1]==32 && line[2]==4 && line[4]==0 && line[5]==1);
        assert(!strcmp(pending,"\xc2\xb6 or |"));
    }
    face_font_ready=false;
    assert(format_hint(plain,src,hint_languages) && !strcmp(plain,"L or R"));
}
