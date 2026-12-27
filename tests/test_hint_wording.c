#include <assert.h>
#include "../source/console_hints.h"

int main(void) {
    static char *t[1805];
    t[360]="start";
    t[746]="START";
    t[617]="Test some areas.";
    t[618]="Only some areas.";
    apply_console_hints("german.txt",t,1805);
    assert(!strcmp(t[617],"Test some areas."));
    apply_console_hints("english.txt",t,1805);
    assert(!strcmp(t[617],"Test these areas."));
    assert(!strcmp(t[618],"Only these areas."));
    t[609]="Los cazarrecompensas [SPECIAL]";
    t[1512]="mobile";
    t[618]="%s cazarrecompensas";
    apply_console_hints("spanish.txt",t,1805);
    assert(!strcmp(t[1512],"Los cazadores de recompensas O"));
    assert(!strcmp(t[618],"%s cazarrecompensas"));
    format_primary_hints("spanish.txt",t,1805);
    assert(!strcmp(t[609],t[1512]));
    char large[HINT_CAPACITY];
    memset(large,'a',sizeof large);
    strcpy(large+sizeof large-sizeof "some areas.","some areas.");
    t[617]=large;
    apply_console_hints("english.txt",t,1805);
    assert(t[617]==large);
}
