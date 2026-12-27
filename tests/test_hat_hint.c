#include <assert.h>
#include "../source/console_hints.h"
#include "../source/pad_buttons.h"

int main(void) {
    static char *table[1805];
    char trooper[]="Use a Hat Machine to get a Stormtrooper disguise.";
    char hunter[]="Use a Hat Machine to get a Bounty Hunter disguise.";
    char hint[]="Press [SPECIAL] at the hat machine to get a disguise.";
    table[360]="Touch";
    table[746]="Start";
    table[1575]=trooper;
    table[1576]=hunter;
    assert(apply_console_hints("english.txt",table,1805)==2);
    assert(table[1575]==trooper);
    assert(!strcmp(table[1576],"O Use a Hat Machine to get a Bounty Hunter disguise."));
    table[612]="Press %s at the hat machine.";
    assert(apply_console_hints("english.txt",table,1805)==1);
    assert(table[1575]==trooper);
    table[612]=hint;
    int ok=0;
    assert(pad_button(AKEYCODE_BUTTON_B,&ok)==GAMEPAD_SPECIAL && ok);
    assert(apply_console_hints("english.txt",table,1805)==2);
    assert(!strcmp(table[1575],"Press O at the hat machine to get a disguise."));
    face_font_ready=true;
    apply_console_hints("english.txt",table,1805);
    assert(!strcmp(table[1575],"Press " FACE_CIRCLE " at the hat machine to get a disguise."));
    assert(table[612]==hint);
    assert(!strcmp(table[1576],FACE_CIRCLE " Use a Hat Machine to get a Bounty Hunter disguise."));
    assert(apply_console_hints("english.txt",table,1805)==2);
    assert(!strcmp(table[1576],FACE_CIRCLE " Use a Hat Machine to get a Bounty Hunter disguise."));
    char oversized[HINT_CAPACITY];
    memset(oversized,'a',sizeof oversized-1);
    oversized[sizeof oversized-1]=0;
    table[1576]=oversized;
    apply_console_hints("english.txt",table,1805);
    assert(table[1576]==oversized);
    table[1576]="Use %s";
    apply_console_hints("english.txt",table,1805);
    assert(!strcmp(table[1576],"Use %s"));
    assert(!strcmp(hunter,"Use a Hat Machine to get a Bounty Hunter disguise."));
    return 0;
}
