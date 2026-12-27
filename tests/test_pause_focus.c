#include <assert.h>
#include "../source/pause_focus.h"

int main(void) {
    char *table[727]={[706]="Resume",[726]="Select"}, line[112];
    unsigned char menu[56]={0};
    for (unsigned alpha=1;alpha<=255;++alpha) {
        for (int focus=0;focus<4;++focus) {
            menu[10]=(unsigned char)focus;
            menu[52]=(unsigned char)(focus!=1);
            for (int locked=0;locked<=1;++locked) {
                int row=locked ? alpha/2 : alpha;
                assert(pause_focus_labels(line,sizeof line,table,menu,row,0,alpha));
                assert(!strcmp(line,locked && focus==1 ? "O  Resume" : "X  Select      O  Resume"));
            }
        }
    }
    menu[10]=1;
    face_font_ready=true;
    assert(pause_focus_labels(line,sizeof line,table,menu,127,0,255));
    assert(!strcmp(line,FACE_CIRCLE "  Resume"));
    assert(!pause_focus_labels(line,sizeof line,table,menu,127,1,255));
    assert(!pause_focus_labels(line,sizeof line,table,menu,0,0,0));
    assert(pause_focus_labels(line,sizeof line,table,menu,-1,0,255));
    assert(!strcmp(line,FACE_CROSS "  Select      " FACE_CIRCLE "  Resume"));
    table[706]=NULL;
    assert(!pause_focus_labels(line,sizeof line,table,menu,127,0,255));
    return 0;
}
