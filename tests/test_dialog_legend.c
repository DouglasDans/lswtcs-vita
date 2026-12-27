#include <assert.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>
typedef struct { int selected, accepted, cancelled; } LanguageMenu;
static int id=3, paused=1, cutscene, measuring, demo, both, controller=1, local=1;
static int *hud_paused=&paused,*hud_cutscene=&cutscene,*storage_stop_draw=&measuring;
static unsigned char alpha=151,*menu_alpha=&alpha;
static char *table[728]={[726]="Select",[727]="Back"};
static char **strings=table, ***hud_strings=&strings;
static int hud_menu_id(void) { return id; }
static int ui_controller(void) { return controller; }
static bool storage_local(void) { return local!=0; }
static int multiplayer(void) { return both; }
static int native_calls, captions;
static char output[112];
static void native(LanguageMenu *menu) { assert(menu); ++native_calls; }
static void legend_text(char *s,float x,float y,float z,float sx,float sy,float sz,
                        int mode,int red,int green,int blue,int opacity) {
    (void)x;(void)y;(void)z;(void)sx;(void)sy;(void)sz;(void)mode;(void)red;(void)green;(void)blue;
    assert(opacity==alpha && strlen(s)<sizeof output && native_calls==1);
    strcpy(output,s);
    ++captions;
}
#include "../source/dialog_legend.h"

static void check(void (*draw)(LanguageMenu *),const char *expected) {
    LanguageMenu menu={1,64,32},before=menu;
    native_calls=captions=0;
    draw(&menu);
    assert(native_calls==1 && captions==(expected!=NULL));
    assert(!memcmp(&menu,&before,sizeof menu));
    if (expected) assert(!strcmp(output,expected));
}

int main(void) {
    dialogs=(DialogDisplay){native,native,&demo,multiplayer};
    check(restart_dialog_draw,"X  Select      O  Back");
    check(exit_dialog_draw,NULL);
    id=6;
    face_font_ready=true;
    check(exit_dialog_draw,FACE_CROSS "  Select      " FACE_CIRCLE "  Back");
    check(restart_dialog_draw,NULL);
    int *guards[]={&paused,&cutscene,&measuring,&demo,&both,&controller,&local};
    for (unsigned i=0;i<sizeof guards/sizeof guards[0];++i) {
        *guards[i]=!*guards[i];check(exit_dialog_draw,NULL);*guards[i]=!*guards[i];
    }
    alpha=0;check(exit_dialog_draw,NULL);alpha=255;
    table[727]=NULL;check(exit_dialog_draw,NULL);
    return 0;
}
