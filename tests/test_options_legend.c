// Exercise the real row hook and renderer without a console.
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>

typedef struct {
    unsigned char prefix[10];
    int16_t focus;
    unsigned char reserved[40];
    int selected;
    unsigned char unused[44];
    int accepted, cancelled;
} LanguageMenu;
typedef void (*MenuUpdate)(LanguageMenu *);
typedef struct { int id; uintptr_t init,draw; MenuUpdate update; } MenuEntry;
typedef struct { unsigned st_value, st_size; } Elf32_Sym;
typedef struct { uintptr_t text_base; int num_dynsym; Elf32_Sym *dynsym; } so_module;
static uintptr_t so_symbol(so_module *m,const char *k){(void)m;(void)k;return 0;}
static uintptr_t *hud_slot(so_module *m,uintptr_t target){(void)m;(void)target;return NULL;}
static void console_row(void) {}
static uintptr_t ui_base;
static int paused,stop,cut,menu_id=25,connected=1,partner,demo;
static int *hud_paused=&paused,*hud_cutscene=&cut;
static unsigned char locked,opacity=128,*menu_alpha=&opacity;
static char *strings[1805]={[706]="Resume",[712]="Options",[727]="Back",[731]="Volume",[832]="Change"};
static char **table=strings, ***hud_strings=&table;
static int menu_number(void){return menu_id;}
static int (*hud_menu_id)(void)=menu_number;
static int control(void){return connected;}
static int (*ui_controller)(void)=control;
static int both(void){return partner;}
static void set(float v){(void)v;assert(0);}
static float get(void){assert(0);return 0;}
static void (*draw_prompt)(char *,char *,bool,bool);
static void (*draw_row)(void *,char *,int,int);
static int rows,lines;
static char caption[112];
static void row(void *menu,char *text,bool flag){(void)menu;(void)text;(void)flag;rows++;}
static uintptr_t text(char *s,float x,float y,float z,float sx,float sy,float sz,
                      int mode,int red,int green,int blue,int alpha) {
    (void)x;(void)y;(void)z;(void)sx;(void)sy;(void)sz;(void)mode;(void)red;(void)green;(void)blue;
    assert(alpha==opacity && strlen(s)<sizeof caption);
    strcpy(caption,s); ++lines;
    return 0;
}
static uintptr_t (*legend_text)(char *,float,float,float,float,float,float,int,int,int,int,int)=text;
#include "../source/storage_display.h"
#include "../source/console_menus.h"

static void check(int focus,int level,const char *expected) {
    LanguageMenu menu={.focus=focus};
    LanguageMenu before=menu;
    sound_level=level;rows=lines=0;
    draw_option_at(0x195e88,&menu,"Music",false);
    assert(!lines);
    draw_option_at(0x195f38,&menu,"Controls",false);
    assert(rows==2 && lines==!!expected && sound_level==level);
    if (expected) assert(!strcmp(caption,expected));
    assert(!memcmp(&menu,&before,sizeof menu));
}
int main(void) {
    so_module unsupported={0};
    install_storage_display(&unsupported);
    storage_stop_draw=&stop;
    install_pause_menu(&unsupported);install_direct_hints(&unsupported);
    assert(!compose_pause_row(NULL,NULL,0,0));
    pause_api=(PauseBindings){.controller=control,.both_active=both,.demo=&demo,.alpha=&opacity,.entry=row};
    set_sound=set;get_sound=get;
    check(0,5,NULL);
    static const char *left="<",*right=">";
    option_left=&left;option_right=&right;music_locked=&locked;
    check(0,5,"X  Change      O  Back");
    face_font_ready=true;paused=1;
    check(0,5,FACE_CROSS "  Change      " FACE_CIRCLE "  Back");
    locked=1;
    check(0,5,FACE_CIRCLE "  Back");
    check(1,5,"<>  Change      " FACE_CIRCLE "  Back");
    check(1,0,">  Change      " FACE_CIRCLE "  Back");
    check(1,10,"<  Change      " FACE_CIRCLE "  Back");
    check(2,10,NULL);check(-1,10,NULL);
    stop=1;check(1,5,NULL);stop=0;
    cut=1;check(1,5,NULL);cut=0;
    connected=0;check(1,5,NULL);connected=1;
    partner=1;check(1,5,NULL);partner=0;
    demo=1;check(1,5,NULL);demo=0;
    menu_id=2;check(1,5,NULL);menu_id=25;
    opacity=0;check(1,5,NULL);opacity=128;
    strings[832]=NULL;check(1,5,FACE_CIRCLE "  Back");
    strings[727]=NULL;check(1,5,NULL);
    return 0;
}
