#include <assert.h>
#include <string.h>
#include "../source/volume_display.h"

int main(void) {
    char out[128];
    for (int level=0;level<=10;level++) {
        assert(volume_label(out,sizeof out,"Volume",level));
        assert((strchr(out,'<')!=NULL)==(sound_step(level,1,0)!=level));
        assert((strchr(out,'>')!=NULL)==(sound_step(level,0,1)!=level));
        if (level==0) assert(!strcmp(out,"Volume   0 / 10 >"));
        if (level==5) assert(!strcmp(out,"Volume   < 5 / 10 >"));
        if (level==10) assert(!strcmp(out,"Volume   < 10 / 10"));
    }
    char longest[114];
    memset(longest,'A',sizeof longest-1);
    longest[sizeof longest-1]=0;
    assert(volume_label(out,sizeof out,longest,9));
    assert(!volume_label(out,sizeof out,"Volume",-1));
    assert(!volume_label(out,sizeof out,"Volume",11));
    assert(!volume_label(out,sizeof out,NULL,5));
    assert(!volume_label(out,sizeof out,"",5));
    return 0;
}
