#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

typedef struct {
    unsigned char reserved[100];
    int accepted,cancelled;
    unsigned char tail[148];
} LanguageMenu;
typedef void (*MenuUpdate)(LanguageMenu *);
static bool local=true,conflict=true;
static bool storage_local(void) { return local; }
static bool menu_cancel_conflict(const LanguageMenu *menu,int id) {
    return conflict && menu->accepted==64 && menu->cancelled==32 && id==8;
}
static int paused,demo,cut,partner;
static int *hud_paused=&paused,*hud_cutscene=&cut;
static int both(void) { return partner; }
#include "../source/mission_ui.h"

static uint32_t pad[5];
static int calls,accepted,edge;
static void native(LanguageMenu *menu) { ++calls;accepted=menu->accepted;edge=pad[2]; }
static void step(bool cancel) {
    LanguageMenu menu={.accepted=64,.cancelled=32};
    uint32_t initial=pad[2];
    calls=0;
    mission_update(&menu);
    assert(calls==1 && accepted==(cancel?0:64) && edge==(cancel?32:(int)initial));
    assert(pad[2]==initial && menu.cancelled==32);
}
int main(void) {
    unsigned char packet[10]={[4]=1}, sys[32]={[28]=20};
    const unsigned char *system=sys;
    int left=5,right=10,focus=0;
    mission_ui=(MissionUI){native,pad,packet,&system,&focus,&left,&right,&demo,both};
    pad[2]=96;step(true);
    pad[2]=64;step(false);pad[2]=96;
    conflict=false;step(false);conflict=true;
    local=false;step(false);local=true;
    packet[5]=1;step(false);packet[5]=0;
    packet[8]=1;step(false);packet[8]=0;
    partner=1;step(false);partner=0;
    paused=1;step(false);paused=0;
    demo=1;step(false);demo=0;
    cut=1;step(false);cut=0;
    char *table[833]={[709]="Exit",[726]="Select",[832]="Change"};
    char line[112];
    assert(mission_labels(line,sizeof line,table));
    assert(!strcmp(line,"R  Change      X  Select      O  Exit"));
    focus=1;
    assert(mission_labels(line,sizeof line,table));
    assert(!strcmp(line,"L R  Change      X  Select      O  Exit"));
    focus=19;
    assert(mission_labels(line,sizeof line,table));
    assert(!strcmp(line,"L  Change      X  Select      O  Exit"));
    focus=20;step(false);assert(!mission_labels(line,sizeof line,table));
    focus=0;sys[28]=1;assert(!mission_labels(line,sizeof line,table));
    sys[28]=20;left=0;assert(!mission_labels(line,sizeof line,table));
    left=5;table[832]=NULL;assert(!mission_labels(line,sizeof line,table));
    system=NULL;step(false);
    return 0;
}
