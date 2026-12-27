#include <assert.h>
#include <string.h>
#include "../source/context_prompts.h"

int main(void) {
    char *strings[1805]={[709]="Exit",[727]="Back",[834]="Buy"};
    char line[112];
    assert(cantina_back_only(line,sizeof line,strings,0x2b6380,13,1,0,834,727,0.25f));
    assert(!strcmp(line,"O  Back"));
    face_font_ready=true;
    assert(cantina_back_only(line,sizeof line,strings,0x2b6380,13,1,0,834,727,0.25f));
    assert(!strcmp(line,FACE_CIRCLE "  Back"));
    assert(!cantina_back_only(line,sizeof line,strings,0x2b6380,13,1,0,834,727,1.0f));
    assert(!cantina_back_only(line,sizeof line,strings,0x2b6380,13,1,0,834,727,0.5f));
    assert(!cantina_back_only(line,sizeof line,strings,0x2b6380,13,1,0,833,727,0.25f));
    assert(!cantina_back_only(line,sizeof line,strings,0x2b6380,13,1,0,834,709,0.25f));
    assert(!cantina_back_only(line,sizeof line,strings,0x2b6380,13,0,0,834,727,0.25f));
    assert(!cantina_back_only(line,sizeof line,strings,0x2b6380,13,1,1,834,727,0.25f));
    assert(!cantina_back_only(line,sizeof line,strings,0x2b6384,13,1,0,834,727,0.25f));
    assert(!cantina_back_only(line,2,strings,0x2b6380,13,1,0,834,727,0.25f));
    assert(!cantina_back_only(line,sizeof line,NULL,0x2b6380,13,1,0,834,727,0.25f));
    for (int menu=-1; menu<=35; ++menu) {
        assert(cantina_back_only(line,sizeof line,strings,0x2b6380,menu,1,0,834,727,0.25f)==(menu==13));
        assert(hide_cantina_arrow("<<",menu,true,false,true)==(menu==13));
    }
    assert(!hide_cantina_arrow("<<",13,false,false,true));
    assert(!hide_cantina_arrow("<<",13,true,true,true));
    assert(!hide_cantina_arrow("<<",13,true,false,false));
    assert(!hide_cantina_arrow(">",13,true,false,true));
    assert(!hide_cantina_arrow(NULL,13,true,false,true));
    strings[727]=NULL;
    assert(!cantina_back_only(line,sizeof line,strings,0x2b6380,13,1,0,834,727,0.25f));
    return 0;
}
