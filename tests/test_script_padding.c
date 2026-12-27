#include <assert.h>
#include "../source/encounters.h"

int main(void) {
    char raw[825],expected[825];
    memset(raw,'x',sizeof raw);
    memset(expected,' ',sizeof raw);
    memcpy(raw,"abc",3);
    memcpy(expected,"abc",3);
    for (unsigned i=3;i+256<sizeof raw;i+=256) memcpy(expected+i,"\r\n",2);
    memcpy(expected+823,"\r\n",2);
    Encounter profile={.length=825,.edits={{3,822,""}}};
    profile.source=script_signature(raw,825);
    profile.result=script_signature(expected,825);
    assert(apply_encounter(&profile,raw,825));
    assert(!memcmp(raw,expected,825));
}
