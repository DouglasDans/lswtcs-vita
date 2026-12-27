#include <assert.h>
#include "../source/console_hints.h"
#include "../source/manual_hints.h"

int main(void) {
    ManualHints catalog = {.ids={{613,1501},{1500,1502}},.count={2,2}};
    uint16_t ids[54];
    for (int icons=0;icons<2;++icons) {
        face_font_ready=icons;
        char *table[1805]={0};
        table[360]="Tap"; table[746]="Start";
        table[613]="Press [ACTION] to dodge incoming blaster bolts.";
        table[1501]="Press [ACTION] to deflect incoming blaster bolts.";
        table[1500]="Gesture A"; table[1502]="Gesture B";
        table[614]="Shoot the cameras.";
        apply_console_hints("english.txt",table,1805);
        format_primary_hints("english.txt",table,1805);
        assert(strstr(table[613],"dodge or deflect"));
        assert(strstr(table[613],icons?FACE_SQUARE:"Square"));
        for (int i=1500;i<=1502;++i) assert(!strcmp(table[613],table[i]));
        for (int c=0;c<2;++c) {
            assert(manual_items(&catalog,table,c,ids)==2);
            assert(ids[0]==catalog.ids[c][0] && ids[1]==614);
        }
        table[614]="%s";
        assert(manual_items(&catalog,table,0,ids)==2 && ids[1]==1501);
        table[613]="[ACTION] custom";table[1501]="%s";
        apply_console_hints("english.txt",table,1805);
        assert(!strcmp(table[613],"[ACTION] custom") && !strcmp(table[1501],"%s"));
    }
}
