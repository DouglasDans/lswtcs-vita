#include <assert.h>
#include "../source/cutscene_choice.h"

static int viewer;
static int player_active(void) { return viewer; }
int main(void) {
    char *table[727]={[706]="Resume",[726]="Select"};
    char line[112];
    int level=-1;
    unsigned char gameplay=0,menu[56]={0};
    CutsceneChoice choice={player_active,&level,&gameplay};
    for (int mask=0;mask<8;mask++) {
        viewer=mask&1;
        gameplay=(mask>>1)&1;
        level=(mask&4)?0:-1;
        for (int focus=0;focus<2;focus++) {
            menu[10]=focus;menu[52]=1-focus;
            assert(cutscene_labels(line,sizeof line,table,menu,&choice,0,255));
            assert(!strcmp(line,!mask && focus ? "O  Resume" : "X  Select      O  Resume"));
            assert(!cutscene_labels(line,sizeof line,table,menu,&choice,1,255));
            assert(!cutscene_labels(line,sizeof line,table,menu,&choice,0,0));
        }
    }
    level=-1;gameplay=0;viewer=0;
    face_font_ready=true;
    assert(cutscene_labels(line,sizeof line,table,menu,&choice,0,127));
    assert(!strcmp(line,FACE_CIRCLE "  Resume"));
    choice=(CutsceneChoice){0};
    assert(cutscene_labels(line,sizeof line,table,menu,&choice,0,255));
    assert(!strcmp(line,FACE_CROSS "  Select      " FACE_CIRCLE "  Resume"));
    return 0;
}
