#include <assert.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <stddef.h>

typedef struct {
    unsigned char prefix[4];
    float active;
    short x, y, min_x, first, max_x, last, id, flags;
    float elapsed, duration;
    unsigned char padding[20];
    int selected;
    unsigned char reserved[12];
    uint32_t edge;
    unsigned char unused[28];
    int accepted, cancelled;
    unsigned char tail[108];
    int blocked;
} LanguageMenu;
_Static_assert(offsetof(LanguageMenu, edge)==0x44 && offsetof(LanguageMenu, blocked)==0xd8 &&
               offsetof(LanguageMenu, accepted)==100, "menu ABI");
typedef struct {uintptr_t text_base;} so_module;
static uintptr_t so_symbol(so_module *m, const char *s) { (void)m; (void)s; return 0; }
static int stop, ready=1, id=1, hidden, updates, calls, opacity;
static uint32_t tag=16, accept=64, cancel=32, skip=0x840;
static const int *storage_stop_draw=&stop;
static bool main_options_ready(void) { return ready; }
static int hud_menu_id(void) { return id; }
static char label[112];
static void original_main_update(LanguageMenu *m) {
    assert(m->accepted && m->selected==3 && !m->cancelled && m->y==2);
    ++updates;
}
static uintptr_t text(char *s,float x,float y,float z,float sx,float sy,float sz,int mode,int r,int g,int b,int a) {
    (void)x;(void)y;(void)z;(void)sx;(void)sy;(void)sz;(void)mode;(void)r;(void)g;(void)b;
    ++calls; opacity=a; snprintf(label,sizeof label,"%s",s); return 0;
}
static uintptr_t (*legend_text)(char *,float,float,float,float,float,float,int,int,int,int,int)=text;
#include "../source/title_legal.h"

int main(void) {
    so_module unsupported={0};
    install_title_legal(&unsupported);
    LanguageMenu m={.active=1,.selected=2,.y=2,.edge=16,.last=2};
    assert(!title_legal_update(&m));
    assert(!title_legal_row(0x192f48,&m,"Legal",255));
    title_api=(TitleLegal){.tag=&tag,.accept=&accept,.cancel=&cancel,.skip=&skip,.hidden=&hidden};
    stop=1; m.last=0;
    assert(title_legal_row(0x192f48,&m,"Legal",0));
    assert(!title_legal_update(&m));
    assert(!calls);
    stop=0; m.last=3;
    assert(!title_legal_row(0x192f48,&m,"Legal",255));
    assert(!title_legal_update(&m));
    m.last=2;
    assert(!title_legal_row(0x192f08,&m,"Options",255));
    assert(!title_legal_row(0x192f48,&m,NULL,255));
    assert(title_legal_row(0x192f48,&m,"Legals",0) && !calls);
    assert(title_legal_row(0x192f48,&m,"Legals",120) && calls==1 && opacity==120);
    assert(strstr(label,"Triangle") && strstr(label,"Legals"));
    face_font_ready=true;
    assert(title_legal_row(0x192f48,&m,"Rechtliches",255) && calls==2);
    assert(strstr(label,FACE_TRIANGLE) && strstr(label,"Rechtliches"));
    assert(title_legal_update(&m) && updates==1 && m.y==2 && m.selected==2 && !m.accepted);
#define REJECT(field,value,restore) do { field=value; assert(!title_legal_update(&m)); field=restore; } while(0)
    REJECT(m.edge,0,16);
    REJECT(m.edge,16|32,16);
    REJECT(m.edge,64,16);
    REJECT(m.edge,256,16);
    REJECT(m.accepted,1,0);
    REJECT(m.cancelled,1,0);
    REJECT(m.active,0,1);
    REJECT(m.duration,1,0);
    REJECT(m.blocked,1,0);
    REJECT(m.selected,3,2);
    REJECT(id,2,1);
    REJECT(stop,1,0);
    REJECT(ready,0,1);
    REJECT(hidden,1,0);
    REJECT(tag,32,16);
    REJECT(accept,16,64);
    REJECT(cancel,16,32);
    REJECT(skip,0x850,0x840);
    assert(updates==1);
    return 0;
}
