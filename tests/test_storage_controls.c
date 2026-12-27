#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    unsigned char prefix[8];
    int16_t x,y,first,top,last,bottom;
    unsigned char reserved[32];
    int selected;
    unsigned char unused[12];
    uint32_t edge;
    unsigned char extra[28];
    int accepted,cancelled;
} LanguageMenu;
_Static_assert(offsetof(LanguageMenu,edge)==68 && offsetof(LanguageMenu,accepted)==100,"menu ABI");
typedef void (*MenuUpdate)(LanguageMenu *);
typedef struct { int id; uintptr_t init,draw; MenuUpdate update; } MenuEntry;
typedef struct { uintptr_t text_base; } so_module;
static uintptr_t so_symbol(so_module *m,const char *s){(void)m;(void)s;return 0;}
static int id=1012,online,connected=1,scene,stop,blocked;
static int *hud_cutscene=&scene;
static unsigned char alpha=128,*menu_alpha=&alpha;
static int current(void){return id;}
static int control(void){return connected;}
static int (*hud_menu_id)(void)=current,(*ui_controller)(void)=control;
static char *strings[1805]={[726]="Select",[727]="Back"},**table=strings,***hud_strings=&table;
static char caption[112];
static uintptr_t show(char *s,float x,float y,float z,float a,float b,float c,int f,int r,int g,int blue,int opacity){
    (void)x;(void)y;(void)z;(void)a;(void)b;(void)c;(void)f;(void)r;(void)g;(void)blue;
    assert(alpha==opacity);
    snprintf(caption,sizeof caption,"%s",s);
    return 0;
}
static uintptr_t (*legend_text)(char *,float,float,float,float,float,float,int,int,int,int,int)=show;
#include "../source/storage_display.h"

static int seen_x,seen_o,calls;
static void original(LanguageMenu *m){++calls;seen_x=m->accepted;seen_o=m->cancelled;}
static void draw(LanguageMenu *m){(void)m;caption[0]=0;}
static LanguageMenu menu={.first=1,.x=2,.last=3,.bottom=1};
static void check(unsigned slot,int x,int o,unsigned edge,int expected){
    int before=calls;
    menu.accepted=x;menu.cancelled=o;menu.edge=edge;
    LanguageMenu prior=menu;
    storage_update(&menu,slot);
    assert(calls==before+1 && seen_x==expected && seen_o==o);
    prior.accepted=expected;
    assert(!memcmp(&prior,&menu,sizeof menu));
}
int main(void){
    so_module unsupported={0};
    install_storage_display(&unsupported);
    int accept=64,cancel=32,card=2,changed=0,count=3,used[3]={1,0,1};
    storage_stop_draw=&stop;storage_no_cancel=&blocked;
    storage_input=(StorageInput){.connected=control,.accept=&accept,.cancel=&cancel,
        .client=&online,.host=&online,.card=&card,.changed=&changed,.slots=&count,.used=used};
    unsigned slots[]={0,8,12,13,16,17};
    for (unsigned i=0;i<6;++i) {
        unsigned slot=slots[i];
        id=1000+(int)slot;
        original_storage_update[slot]=original;
        check(slot,64,32,96,0);
        check(slot,64,0,64,64);
        check(slot,0,32,32,0);
        check(slot,1,32,96,1);
        check(slot,64,1,96,64);
        check(slot,64,32,64,64);
        check(slot,64,32,96|0x1000,64);
        ++id;check(slot,64,32,96,64);
    }
    id=1000;blocked=1;check(0,64,32,96,0);blocked=0;
    id=1012;
    connected=0;check(12,64,32,96,64);connected=1;
    online=1;check(12,64,32,96,64);online=0;
    scene=1;check(12,64,32,96,64);scene=0;
    accept=16;check(12,64,32,96,64);accept=64;
    cancel=16;check(12,64,32,96,64);cancel=32;
    original_storage[12]=draw;
    face_font_ready=true;
    const char *both=FACE_CROSS "  Select      " FACE_CIRCLE "  Back";
    const char *back=FACE_CIRCLE "  Back";
    load_slots_draw(&menu);assert(!strcmp(caption,back));
    menu.x=1;load_slots_draw(&menu);assert(!strcmp(caption,both));
    menu.x=3;load_slots_draw(&menu);assert(!strcmp(caption,both));
    menu.x=0;load_slots_draw(&menu);assert(!strcmp(caption,both));
    menu.x=4;load_slots_draw(&menu);assert(!strcmp(caption,both));
    menu.x=2;menu.y=1;load_slots_draw(&menu);assert(!strcmp(caption,both));
    menu.y=0;changed=1;load_slots_draw(&menu);assert(!strcmp(caption,both));
    changed=0;card=1;load_slots_draw(&menu);assert(!strcmp(caption,both));
    card=2;count=1;load_slots_draw(&menu);assert(!strcmp(caption,both));
    count=7;load_slots_draw(&menu);assert(!strcmp(caption,both));
    count=3;load_slots_draw(&menu);assert(!strcmp(caption,back));
    assert(used[0] && !used[1] && used[2]);
    return 0;
}
