#include <assert.h>
#include "../source/face_icons.h"
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stdio.h>

typedef struct { unsigned char data[68]; uint32_t edge; unsigned char unused[28]; int accepted,cancelled; } LanguageMenu;
typedef void (*MenuUpdate)(LanguageMenu *);
typedef struct { int id; uintptr_t init,draw; MenuUpdate update; } MenuEntry;
typedef struct { uintptr_t text_base; } so_module;
static uintptr_t so_symbol(so_module *m,const char *n) { (void)m;(void)n;return 0; }
static int menu=1005,connected=1,net,stop,cut,disabled;
static int *hud_cutscene=&cut;
static unsigned char alpha=230,*menu_alpha=&alpha;
static char *table[728]={[727]="Back"},**strings=table,***hud_strings=&strings;
static int id(void) { return menu; }
static int controller(void) { return connected; }
static int (*hud_menu_id)(void)=id,(*ui_controller)(void)=controller;
static int labels,draws,backs;
static uintptr_t text(char *line,float x,float y,float z,float sx,float sy,float sz,
                      int f,int r,int g,int b,int opacity) {
    (void)x;(void)y;(void)z;(void)sx;(void)sy;(void)sz;(void)f;(void)r;(void)g;(void)b;
    assert(opacity==alpha && draws>0 && !strcmp(line,FACE_CIRCLE "  Back"));
    ++labels;
    return 0;
}
static uintptr_t (*legend_text)(char *,float,float,float,float,float,float,int,int,int,int,int)=text;
#include "../source/storage_display.h"

static void draw(LanguageMenu *m) { (void)m; ++draws; }
static void update(LanguageMenu *m) { backs+=!!m->accepted+!!m->cancelled; }
int main(void) {
    so_module unsupported={0};
    install_storage_display(&unsupported);
    assert(!no_data_ready());
    int accept=64,cancel=32;
    storage_input=(StorageInput){.connected=controller,.accept=&accept,.cancel=&cancel,.client=&net,.host=&net};
    storage_stop_draw=&stop;storage_no_cancel=&disabled;
    original_storage[5]=draw;original_storage_update[5]=update;
    face_font_ready=true;
    assert(no_data_ready());
    for (int keys=0;keys<4;keys++) {
        LanguageMenu m={.edge=keys*32,.accepted=(keys&2)*32,.cancelled=(keys&1)*32};
        no_data_draw(&m);backs=0;no_data_update(&m);
        assert(backs==!!keys);
    }
    assert(labels==4 && draws==4);
    LanguageMenu m={0};
    int *guards[]={&net,&stop,&cut,&connected};
    for (unsigned i=0;i<sizeof guards/sizeof guards[0];++i) {
        *guards[i]=!*guards[i];no_data_draw(&m);*guards[i]=!*guards[i];
    }
    table[727]=NULL;no_data_draw(&m);
    assert(!no_data_ready() && labels==4 && draws==9);
    return 0;
}
