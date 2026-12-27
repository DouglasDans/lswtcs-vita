#include "../source/console_hints.h"
#include "../source/console_flow.h"
#include <assert.h>
int main(void) {
    static char *t[1805];
    t[360]="Tap"; t[746]="START"; t[602]="[TAG]";t[613]="[ACTION]";t[630]="[SQUARE]";
    assert(!format_primary_hints("credits.txt",t,1805));
    assert(format_primary_hints("English.txt",t,1805)==3);
    assert(!strcmp(t[602],"Triangle") && !strcmp(t[613],"Square"));
    assert(!format_primary_hints("English.txt",t,1805));
    unsigned char hints[55*36]={0};
    for (int i=0;i<54;++i) {
        uint16_t id=i==0?356:i==10?602:i==53?1577:601;
        memcpy(hints+i*36,&id,2);
    }
    memset(hints+54*36,255,2);
    memset(hints+10*36+2,255,2);
    assert(direct_hints(hints,sizeof hints)==54);
    assert(!memcmp(hints+10*36,hints+10*36+2,2));
}
