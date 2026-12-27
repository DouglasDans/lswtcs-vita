#include <assert.h>
#include "../source/console_hints.h"

int main(void) {
    static char *table[1805];
    char lever[] = "Press [O] to pull levers.";
    char sith[] = "Only Sith characters can use Dark Force objects.";
    char mobile[] = "Press [SPECIAL] near a lever.";
    char shop[] = "Only Sith. Unlock characters in the shop.";
    table[360]="Touch";
    table[746]="Start";
    table[1548]=mobile;
    table[1549]="Tap a lever.";
    table[1571]=shop;
    table[656]="Press %s";
    table[619]="Only %s";
    apply_console_hints("english.txt",table,1805);
    assert(table[1571]==shop);
    assert(!strcmp(table[1549],"Press O near a lever."));
    table[619]=sith;
    table[656]=lever;
    table[1548]=mobile;
    apply_console_hints("english.txt",table,1805);
    assert(!strcmp(table[1548],"Press O to pull levers."));
    assert(!strcmp(table[1549],table[1548]));
    assert(!strcmp(table[1571],sith));
    face_font_ready=true;
    apply_console_hints("english.txt",table,1805);
    assert(!strcmp(table[1548],"Press " FACE_CIRCLE " to pull levers."));
    assert(!strcmp(table[1549],table[1548]));
    assert(table[619]==sith && table[656]==lever);
    assert(!strcmp(lever,"Press [O] to pull levers."));
    return 0;
}
