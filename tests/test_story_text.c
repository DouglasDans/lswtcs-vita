#include "../source/story_text.h"
#include <assert.h>

int main(void) {
    static char *table[1805];
    char play[]="Ver";
    table[833]=play;
    table[1209]="Press [[start]]";
    table[1425]="ARCADE";
    assert(!story_text("spanish.txt",table,1804));
    assert(!story_text("english.txt",table,1805));
    assert(!story_text("spanish_credits.txt",table,1805));
    play[0]='v';
    assert(!story_text("spanish.txt",table,1805));
    play[0]='V';
    assert(story_text("stuff/text/SPANISH.TXT",table,1805)==1);
    assert(!strcmp(table[833],"Jugar") && !strcmp(play,"Ver"));
    assert(!strcmp(table[1209],"Press [[start]]") && !strcmp(table[1425],"ARCADE"));
    assert(!story_text("spanish.txt",table,1805));
    table[561]="LA MENACE FANTOME";
    assert(story_text("stuff\\text\\french.txt",table,1805)==1);
    assert(!strcmp(table[561],"LA MENACE FANTÔME"));
    assert(!strcmp(table[833],"Jugar"));
}
