#include <assert.h>
#include <string.h>
#include "../source/console_hints.h"

int main(void) {
    static char *table[1805];
    table[360] = "touch";
    table[746] = "START";
    table[374] = "tap";
    table[604] = "Build with [SPECIAL]";
    table[1521] = "move";
    table[1532] = "%s";
    table[1531] = "controller";
    assert(apply_console_hints("stuff/text/english_credits.txt", table, 1805) == 0);
    assert(apply_console_hints("english.txt", table, 374) == 0);
    assert(apply_console_hints("japanese.txt", table, 1805) == 0);
    assert(!strcmp(table[374], "tap"));
    assert(apply_console_hints("STUFF\\TEXT\\ENGLISH.TXT", table, 1805) == 3);
    assert(strcmp(table[360],"START") == 0);
    assert(strcmp(table[374],"Build with O") == 0);
    assert(strstr(table[1521],"stick"));
    assert(strcmp(table[1532],"%s") == 0 && !table[1557]);
    assert(strcmp(table[604],"Build with [SPECIAL]") == 0);
    assert(strcmp(table[1531],"controller") == 0);
    table[1544] = "gesture";
    table[1545] = "gesture";
    apply_console_hints("french.txt", table, 1805);
    assert(strstr(table[1544], "Carré") && !strcmp(table[1544],table[1545]));
    table[1505] = "gesture";
    table[1506] = "gesture";
    apply_console_hints("spanish.txt", table, 1805);
    assert(!strchr(table[1505], ']') && strstr(table[1506], " O "));
    table[604] = "Build %s";
    table[374] = "original";
    apply_console_hints("english.txt", table, 1805);
    assert(!strcmp(table[374],"original"));
}
