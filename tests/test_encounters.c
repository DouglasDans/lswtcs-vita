#include <assert.h>
#include "../source/encounters.h"

int main(void) {
    char raw[]="aa123bb456cc\r\n";
    const char expected[]="aaxx123bbcc \r\n";
    Encounter profile={.length=sizeof raw-1,.edits={{2,0,"xx"},{7,3,""}}};
    profile.source=script_signature(raw,profile.length);
    profile.result=script_signature(expected,profile.length);
    assert(!apply_encounter(&profile,raw,profile.length-1));
    assert(!strcmp(raw,"aa123bb456cc\r\n"));
    ++profile.result;
    assert(!apply_encounter(&profile,raw,profile.length));
    assert(!strcmp(raw,"aa123bb456cc\r\n"));
    --profile.result;
    assert(apply_encounter(&profile,raw,profile.length));
    assert(!memcmp(raw,expected,sizeof raw));
    assert(!apply_encounter(&profile,raw,profile.length));
    profile.source=profile.result;
    profile.edits[1].at=255;
    assert(!apply_encounter(&profile,raw,profile.length));
    assert(!memcmp(raw,expected,sizeof raw));
    assert(!match_encounter(NULL,1,raw,1));
    assert(!match_encounter((unsigned char *)raw,0,raw,12));
}
