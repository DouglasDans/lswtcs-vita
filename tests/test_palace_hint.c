#include <assert.h>
#include "../source/console_hints.h"
#include "../source/expanded_scripts.h"

int main(void) {
    static char *t[1805];
    t[360]="Tap"; t[746]="Start"; t[630]="Special Jedi attack [SQUARE]";
    t[1546]="Double jump [ACTION]"; t[1547]="Double jump";
    assert(apply_console_hints("english.txt",t,1805));
    assert(!strcmp(t[1546],"Special Jedi attack Square"));
    assert(!strcmp(t[1546],t[1547]));
    assert(!strcmp(t[630],"Special Jedi attack [SQUARE]"));

    static unsigned char archive[20273];
    assert(!palace_hint_present(archive,6,(char *)archive+3363,41));
    assert(!palace_hint_present(NULL,6,NULL,41));
    assert(!palace_hint_present(archive,5,(char *)archive+2498,322));
}
