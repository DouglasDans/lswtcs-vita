#include <assert.h>
#include <string.h>
#include "../source/editor_legend.h"

int main(void) {
    char *strings[84] = { [76]="Change Character", [83]="Random" };
    char line[128];
    uint32_t character[0x174/4] = {0};
    assert(!editor_random_available(character));
    character[0x170/4] = 1;
    for (int i=0; i<9; ++i) {
        character[0x48/4+i]=2;
        assert(!editor_random_available(character));
        character[0x24/4+i]=1;
        assert(editor_random_available(character));
        character[0x48/4+i]=0;
    }
    character[0x48/4]=2;
    character[0x170/4]=0;
    assert(!editor_random_available(character));
    assert(editor_action_labels(line,sizeof line,strings,false));
    assert(!strcmp(line,"X  Change Character"));
    assert(editor_action_labels(line,sizeof line,strings,true));
    assert(!strcmp(line,"X  Change Character      Square  Random"));
    face_font_ready=true;
    assert(editor_action_labels(line,sizeof line,strings,true));
    assert(!strcmp(line,FACE_CROSS "  Change Character      " FACE_SQUARE "  Random"));
    strings[83]=NULL;
    assert(editor_action_labels(line,sizeof line,strings,true));
    assert(!strcmp(line,FACE_CROSS "  Change Character"));
    strings[76]="";
    assert(!editor_action_labels(line,sizeof line,strings,true));
    return 0;
}
