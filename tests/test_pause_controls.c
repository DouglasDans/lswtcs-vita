#include <assert.h>
#include "../source/pause_controls.h"
int main(void) {
    char *t[1805]={0}, buf[112];
    t[706]="Resume";
    t[726]="Select";
    for (int i=0;i<4;++i) {
        assert(pause_command(2,true,i,0,1)==PAUSE_RESUME);
        assert(pause_command(2,true,i,1,1)==PAUSE_RESUME);
        assert(pause_command(2,true,i,0,0)==PAUSE_NATIVE);
        assert(pause_command(25,true,i,1,1)==PAUSE_NATIVE);
        assert(pause_command(2,false,i,1,1)==PAUSE_NATIVE);
        assert(pause_command(2,true,i,1,0)==(i?pause_native_index(i):PAUSE_RESUME));
    }
    assert(pause_command(2,true,4,1,0)==PAUSE_IGNORE);
    assert(pause_command(2,true,-1,1,0)==PAUSE_IGNORE);
    assert(!pause_labels(buf,sizeof buf,t,1,255));
    assert(!pause_labels(buf,sizeof buf,t,0,0));
    assert(pause_labels(buf,sizeof buf,t,0,255));
    assert(!strcmp(buf,"X  Select      O  Resume"));
    face_font_ready=true;
    assert(pause_labels(buf,sizeof buf,t,0,255));
    assert(!strcmp(buf, FACE_CROSS "  Select      " FACE_CIRCLE "  Resume"));
    t[706]=NULL;
    assert(!pause_labels(buf,sizeof buf,t,0,255));
}
