#include <assert.h>
#include "../source/console_hints.h"

static char *table[1805];

static void check_jump(const char *lang, const char *one, const char *two) {
    assert(!strcmp(table[1540],one));
    assert(!strcmp(table[1541],one));
    assert(!strcmp(table[1542],two));
    assert(!strcmp(table[1543],two));
    assert(!strcmp(table[1577],two));
    format_primary_hints(lang,table,1805);
    apply_console_hints(lang,table,1805);
    assert(!strcmp(table[1540],one) && !strcmp(table[1542],two));
}

int main(void) {
    table[360]="Tap";
    table[746]="Start";
    table[1540]=table[1541]=table[1542]=table[1543]=table[1577]="gesture";
    char original[]="Press [X] to jump. Press [X] in the air.";
    table[632]=original;
    assert(apply_console_hints("english.txt",table,1805)==6);
    assert(table[632]==original && !strcmp(original,"Press [X] to jump. Press [X] in the air."));
    check_jump("english.txt","Press X to jump.","Press X in the air.");
    assert(!strcmp(table[632],"Press X to jump. Press X in the air."));

    face_font_ready=true;
    table[632]="Drücke [X]. Drücke erneut [X].";
    apply_console_hints("german.txt",table,1805);
    check_jump("german.txt","Drücke " FACE_CROSS ".","Drücke erneut " FACE_CROSS ".");
    table[632]="Only [X].";
    apply_console_hints("english.txt",table,1805);
    assert(!strcmp(table[1540],"Only " FACE_CROSS "."));
    assert(!strcmp(table[1542],table[1540]));
    table[632]="Use [X]. Without a second button.";
    apply_console_hints("english.txt",table,1805);
    assert(!strcmp(table[1540],"Use " FACE_CROSS ". Without a second button."));
    table[632]="Press [X]. %s [X].";
    table[1540]="original";
    apply_console_hints("english.txt",table,1805);
    assert(!strcmp(table[1540],"original"));
    return 0;
}
