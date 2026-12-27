#include <assert.h>
#include "../source/title_actions.h"

int main(void) {
    int level=1,demo=0;
    float timer=4.0f,positive=1.0f;
    unsigned char menus[0x268c+0x100]={0}, *menu=menus+0x268c;
    char *strings[728]={[726]="Select",[727]="Back"};
    char line[112];
    TitleActions t={menus,&level,&timer,&demo};
    assert(!title_action_labels(line,sizeof line,&t,menu,strings,"Legals"));
    memcpy(menu+4,&positive,4);
    assert(title_action_labels(line,sizeof line,&t,menu,strings,"Legals"));
    assert(!strcmp(line,"X  Select      O  Back      Triangle  Legals"));
    face_font_ready=true;
    assert(title_action_labels(line,sizeof line,&t,menu,strings,"Légalités"));
    assert(!strcmp(line,FACE_CROSS "  Select      " FACE_CIRCLE "  Back      " FACE_TRIANGLE "  Légalités"));
    assert(!title_action_labels(line,sizeof line,&t,menus,strings,"Legals"));
    assert(!title_action_labels(line,sizeof line,&t,menu,strings,""));
    level=0;assert(!title_action_labels(line,sizeof line,&t,menu,strings,"Legals"));level=1;
    demo=1;assert(!title_action_labels(line,sizeof line,&t,menu,strings,"Legals"));demo=0;
    timer=3.99f;assert(!title_action_labels(line,sizeof line,&t,menu,strings,"Legals"));timer=4;
    menus[20]=2;assert(!title_action_labels(line,sizeof line,&t,menu,strings,"Legals"));menus[20]=0;
    menu[0xd8]=1;assert(!title_action_labels(line,sizeof line,&t,menu,strings,"Legals"));menu[0xd8]=0;
    memcpy(menu+0x1c,&positive,4);
    assert(!title_action_labels(line,sizeof line,&t,menu,strings,"Legals"));
    memcpy(menu+0x18,&positive,4);
    strings[727]=NULL;
    assert(!title_action_labels(line,sizeof line,&t,menu,strings,"Legals"));
    return 0;
}
