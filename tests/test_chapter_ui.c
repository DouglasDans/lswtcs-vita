#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include "../source/context_prompts.h"
typedef struct { unsigned char unused[100]; int accepted,cancelled; unsigned char tail[148]; } LanguageMenu;
typedef void (*MenuUpdate)(LanguageMenu *);
static int paused,demo,both,cut,menu_id=15,local=1;
static const int *hud_paused=&paused,*hud_cutscene=&cut;
static bool storage_local(void) { return local; }
static int partner(void) { return both; }
static bool menu_cancel_conflict(const LanguageMenu *menu,int id) {
    return id==menu_id && menu->accepted==64 && menu->cancelled==32 && storage_local();
}
static BonusDisplay bonus_display;
#include "../source/chapter_ui.h"

static uint32_t pad[5];
static int seen,calls;
static void native(LanguageMenu *menu) {
    ++calls;
    seen=menu->accepted;
    assert(pad[2]==(seen?96:32));
    assert(menu->cancelled==32);
}
static void check(MenuUpdate update,bool back) {
    LanguageMenu m={.accepted=64,.cancelled=32};
    calls=0;pad[2]=96;
    update(&m);
    assert(calls==1 && pad[2]==96 && seen==(back?0:64));
}
int main(void) {
    int phase=0,focus=0,arcade=0,level=0,n=1;
    unsigned char bonus=0,episodes=0,packet[10]={[4]=1},data[324]={0},finished[12]={0};
    const unsigned char *levels=data;
    bonus_display=(BonusDisplay){&arcade,&level,&n,&n,&levels,NULL};
    int8_t episode=0;
    const unsigned char *saved=finished;
    chapters=(ChapterUI){native,native,native,pad,packet,&phase,&bonus,&episodes,&focus,finished,&demo,partner,
                          &episode,&n,&levels,&saved};
    assert(episode_closed());
    finished[0]=1;assert(!episode_closed());finished[0]=0;
    episode=-1;assert(!episode_closed());episode=0;
    data[4]=1;assert(!episode_closed());data[4]=0;
    episodes=1;assert(!episode_closed());episodes=0;
    check(mode_update,true);
    menu_id=16;check(bonus_update,true);
    bonus=1;check(bonus_update,false);bonus=0;
    arcade=1;check(bonus_update,false);arcade=0;
    menu_id=18;check(episode_update,true);
    episodes=1;check(episode_update,false);episodes=0;
    menu_id=15;
    int *guards[]={&paused,&demo,&both,&cut,&phase,&local};
    for (unsigned i=0;i<sizeof guards/sizeof guards[0];++i) {
        *guards[i]=!*guards[i];check(mode_update,false);*guards[i]=!*guards[i];
    }
    packet[5]=1;check(mode_update,false);packet[5]=0;
    assert(!chapter_unfinished());
    for (focus=1;focus<=2;focus++) {
        assert(chapter_unfinished());
        finished[0]=1;assert(!chapter_unfinished());finished[0]=0;
        data[175]=255;assert(!chapter_unfinished());data[175]=0;
        level=1;assert(!chapter_unfinished());level=0;
        phase=3;assert(!chapter_unfinished());phase=0;
    }
    assert(!chapter_unfinished());
    return 0;
}
