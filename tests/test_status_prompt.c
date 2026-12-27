#include <assert.h>
#include <string.h>
#include "../source/context_prompts.h"

int main(void) {
    char *strings[1805] = { [726]="Select", [727]="Back" };
    char line[112];
    // Prompt_LSW_Update opens 1024, then Prompt_LSW_Draw supplies Select.
    assert(status_legend(line,sizeof line,strings,0x264bd4,1024,1,0,726,-1));
    assert(!strcmp(line,"X  Select"));
    face_font_ready=true;
    assert(status_legend(line,sizeof line,strings,0x264bd4,1024,1,0,726,-1));
    assert(!strcmp(line,FACE_CROSS "  Select"));
    for (int menu=1000;menu<=1026;++menu) {
        assert(status_legend(line,sizeof line,strings,0x264bd4,menu,1,0,726,-1)==(menu==1024));
        assert(!status_legend(line,sizeof line,strings,0x25f6e8,menu,1,0,726,-1));
        assert(!status_legend(line,sizeof line,strings,0x2b6380,menu,1,0,726,-1));
    }
    assert(!status_legend(line,sizeof line,strings,0x264bd0,1024,1,0,726,-1));
    assert(!status_legend(line,sizeof line,strings,0x264bd4,1024,0,0,726,-1));
    assert(!status_legend(line,sizeof line,strings,0x264bd4,1024,1,1,726,-1));
    assert(!status_legend(line,sizeof line,strings,0x264bd4,1024,1,0,727,-1));
    assert(!status_legend(line,sizeof line,strings,0x264bd4,1024,1,0,726,727));
    assert(!status_legend(line,2,strings,0x264bd4,1024,1,0,726,-1));
    strings[726]=NULL;
    assert(!status_legend(line,sizeof line,strings,0x264bd4,1024,1,0,726,-1));
    unsigned char packet[0x14c]={0};
    assert(!hide_status_arrow("<<",1024,true,false,false,NULL));
    for (unsigned bits=0; bits<64; ++bits) {
        packet[0xa4]=bits&1;
        packet[0xa5]=bits&2;
        packet[0xb2]=bits&4;
        assert(hide_status_arrow("<<",1024,bits&8,bits&16,bits&32,packet)==(bits==13));
    }
    packet[0xa5]=0;
    for (int menu=-1;menu<=1026;++menu)
        assert(hide_status_arrow("<<",menu,true,false,false,packet)==(menu==1024));
    assert(!hide_status_arrow(">",1024,true,false,false,packet));
    assert(!hide_status_arrow("II",1024,true,false,false,packet));
    assert(!hide_status_arrow(NULL,1024,true,false,false,packet));
    return 0;
}
