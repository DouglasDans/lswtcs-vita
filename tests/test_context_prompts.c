#include <assert.h>
#include <string.h>
#include "../source/context_prompts.h"

int main(void) {
    char *strings[1805] = {0};
    strings[726] = "Select";
    strings[727] = "Back";
    strings[709] = "Exit";
    strings[90] = "Play";
    char text[112];
    assert(status_legend(text,sizeof text,strings,0x264bd4,-1,1,0,726,-1));
    assert(!strcmp(text,"X  Select"));
    assert(status_legend(text,sizeof text,strings,0x25f6e8,-1,1,0,726,-1));
    assert(!strcmp(text,"X  Select"));
    assert(!status_legend(text,sizeof text,strings,0x264bd4,-1,1,0,726,727));
    assert(status_legend(text,sizeof text,strings,0x2b6380,-1,1,0,90,709));
    assert(!strcmp(text,"X  Play      O  Exit"));
    assert(status_legend(text,sizeof text,strings,0x2b6380,-1,1,0,-1,727));
    assert(!strcmp(text,"O  Back"));
    assert(!status_legend(text,sizeof text,strings,0x2b6380,-1,1,0,-1,-1));
    assert(!status_legend(text,sizeof text,strings,0x2b6380,-1,1,0,1805,727));
    assert(!status_legend(text,sizeof text,strings,0x2b6380,-1,1,0,91,727));
    assert(!status_legend(text,sizeof text,strings,0x2b6380,-1,0,0,90,709));
    assert(!status_legend(text,sizeof text,strings,0x2b6380,-1,1,1,90,709));
    assert(!status_legend(text,sizeof text,strings,0x2b6384,-1,1,0,90,709));
    assert(!status_legend(text,sizeof text,strings,0x2b6380,21,1,0,90,709));
    assert(!status_legend(text,sizeof text,strings,0x264bd4,1009,1,0,726,-1));
    assert(!status_legend(text,2,strings,0x264bd4,-1,1,0,726,-1));
    assert(!status_legend(text,sizeof text,NULL,0x264bd4,-1,1,0,726,-1));
    assert(storage_legend(text,sizeof text,strings,1000,true));
    assert(!strcmp(text,"X  Select"));
    assert(storage_legend(text,sizeof text,strings,1000,false));
    assert(!strcmp(text,"X  Select      O  Back"));
    for (int id = 1001; id < 1025; ++id) {
        bool interactive = id==1008 || id==1012 || id==1013 || id==1016 || id==1017;
        assert(storage_legend(text,sizeof text,strings,id,false) == interactive);
        if (interactive) assert(!strcmp(text,"X  Select      O  Back"));
    }
    assert(!storage_legend(text,sizeof text,strings,0,false));
    assert(!storage_legend(text,sizeof text,NULL,1008,false));
    assert(!storage_legend(text,3,strings,1013,false));
}
