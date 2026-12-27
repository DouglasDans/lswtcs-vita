#include <assert.h>
#include "../source/controller_ui.h"
#include "../source/context_prompts.h"
#include "../source/console_hints.h"

int main(void) {
    char out[HINT_CAPACITY];
    char *text[1805]={0};
    text[726]="Select"; text[727]="Back";
    assert(!matches_face_font(NULL,4096));
    assert(!matches_face_font((unsigned char *)out,sizeof out));
    assert(action_labels(out,sizeof out,text,726,727));
    assert(!strcmp(out,"X  Select      O  Back"));
    face_font_ready=true;
    assert(controller_legend(out,sizeof out,text,8,1,0,726,727));
    assert(!strcmp(out,"\xc3\xbd  Select      \xc3\xbe  Back"));
    assert(!action_labels(out,strlen(out),text,726,727));
    assert(storage_legend(out,sizeof out,text,1000,true));
    assert(!strcmp(out,"\xc3\xbd  Select"));
    for (unsigned i=0;i<6;i++) {
        const HintLanguage *lang=&hint_languages[i];
        assert(format_hint(out,"[JUMP][SPECIAL][ACTION][TAG]",lang));
        assert(!strcmp(out,"\xc3\xbd\xc3\xbe\xc3\xbb\xc3\xbf"));
        assert(format_hint(out,lang->move_shoot,lang) && strstr(out,FACE_SQUARE));
        assert(format_hint(out,lang->green,lang) && strstr(out,FACE_CROSS));
        assert(format_hint(out,"[TOGGLELEFT] [TOGGLERIGHT]",lang));
        assert(!strcmp(out,"L R"));
    }
    text[360]="touch"; text[746]="START";
    text[1518]="Press [SPECIAL] to attach."; text[1519]="Fly near.";
    assert(apply_console_hints("english.txt",text,1805)==2);
    assert(!strcmp(text[1519],"Press \xc3\xbe to attach."));
    assert(!strcmp(text[1518],"Press [SPECIAL] to attach."));
}
