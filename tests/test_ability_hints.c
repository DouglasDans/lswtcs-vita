#include <assert.h>
#include "../source/console_hints.h"

int main(void) {
    static char *table[1805];
    char metal[] = "Use a thermal detonator on shiny objects.";
    char hatch[] = "Only small characters fit. Unlock characters in the shop.";
    char protocol[] = "A Protocol Droid is required. Unlock characters in the shop.";
    char astro[] = "An Astromech Droid is required. Unlock characters in the shop.";
    char gate[] = "Shop locked.";
    table[360]="Touch";
    table[746]="Start";
    table[643]=metal;
    table[1561]=gate;
    table[1565]="Shiny object. Unlock characters.";
    table[1570]=hatch;
    table[1572]=protocol;
    table[1573]="An Astromech Droid is required. Look nearby.";
    apply_console_hints("english.txt",table,1805);
    assert(table[1570]==hatch && table[1572]==protocol);
    table[1573]=astro;
    assert(!apply_console_hints("unknown.txt",table,1805));
    assert(table[1573]==astro);
    assert(apply_console_hints("english.txt",table,1805)==5);
    assert(!strcmp(table[1565],metal));
    assert(!strcmp(table[1570],"Only small characters fit."));
    assert(!strcmp(table[1572],"A Protocol Droid is required."));
    assert(!strcmp(table[1573],"An Astromech Droid is required."));
    assert(apply_console_hints("english.txt",table,1805)==2);
    assert(!strcmp(table[1573],"An Astromech Droid is required."));
    assert(table[1561]==gate && table[643]==metal);
    assert(strstr(hatch,". Unlock") && strstr(protocol,". Unlock") && strstr(astro,". Unlock"));
    return 0;
}
