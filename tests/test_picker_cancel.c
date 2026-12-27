#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef struct { uintptr_t text_base; } so_module;
static uintptr_t so_symbol(so_module *m,const char *name){ (void)m; (void)name; return 0; }
static uintptr_t *hud_slot(so_module *m,uintptr_t target){ (void)m; (void)target; return NULL; }
typedef struct { uint32_t buttons; } SceCtrlData;
enum { SCE_CTRL_CIRCLE=0x2000, SCE_CTRL_CROSS=0x4000 };
static uint32_t buttons=SCE_CTRL_CIRCLE;
static int count=1, connected=1, menu=17;
static int sceCtrlPeekBufferPositive(int port,SceCtrlData *pad,int n) {
    assert(port==0 && n==1);
    pad->buttons=buttons;
    return count;
}
static int controller(void) { return connected; }
static int menu_id(void) { return menu; }
static int (*ui_controller)(void)=controller, (*hud_menu_id)(void)=menu_id;
static int cutscene;
static const int *hud_cutscene=&cutscene;
static uintptr_t ui_base;
static char *labels[729]={[709]="Exit",[726]="Select",[728]="Cancel"}, **table=labels;
static char ***hud_strings=&table;
static char caption[112];
static uintptr_t text(char *s,float x,float y,float z,float a,float b,float c,
                      int mode,int r,int g,int blue,int alpha) {
    (void)x;(void)y;(void)z;(void)a;(void)b;(void)c;(void)mode;(void)r;(void)g;(void)blue;(void)alpha;
    snprintf(caption,sizeof caption,"%s",s);
    return 0;
}
static uintptr_t (*native_text)(char *,float,float,float,float,float,float,int,int,int,int,int)=text;
#include "../source/free_play.h"

static int mode=1, choice[2]={1,0}, demo, client, host, updates;
static unsigned char packet[6]={[4]=1}, gamepad[12], nupad[0x8c];
static uint32_t cancel=32, accept=64;
static float timer, observed;
static int process_cancel=1;
static void draw(void) { caption[0]=0; }
static void update(void) {
    ++updates;
    observed=timer;
    // Native order: decrement, promote only when negative, then test Back.
    if (timer>0) timer-=0.016f;
    if (choice[0]==1 && timer<0) choice[0]=2;
    if (process_cancel && choice[0]==1 && timer==0 && nupad[0x88]==32) {
        choice[0]=0;
        timer=0.75f;
    }
}
static void check_unchanged(void) {
    timer=0.5f;
    int before=updates;
    update_picker();
    assert(observed==0.5f && updates==before+1 && timer>0);
}
int main(void) {
    so_module unsupported={0};
    install_free_play(&unsupported);
    free_update=update; free_draw=draw; free_mode=&mode; free_choice=choice;
    menu_packet=packet; choice_animation=&timer;
    const unsigned char *ptr=nupad;
    memcpy(gamepad,&ptr,sizeof ptr);
    gamepad[8]=32; nupad[0x88]=32;
    check_unchanged();
    picker_cancel=(PickerCancel){.pad=gamepad,.cancel=&cancel,.accept=&accept,
                                  .demo=&demo,.client=&client,.host=&host};
    draw_picker();
    assert(strstr(caption,"Cancel") && !strstr(caption,"Select"));
    timer=0.5f;
    update_picker();
    assert(observed==0 && choice[0]==0 && timer==0.25f);
    draw_picker();
    assert(!*caption);
    timer=0;
    draw_picker();
    assert(strstr(caption,"Select") && strstr(caption,"Exit"));
    choice[0]=1; timer=0.001f;
    update_picker();
    assert(choice[0]==0 && observed==0 && timer>0.74f && timer<0.75f);
    choice[0]=1; timer=0.75f;
    update_picker();
    assert(choice[0]==0 && observed==0 && timer==0);
    choice[0]=1;
#define REJECT(field,value,restore) do { field=value; check_unchanged(); field=restore; } while(0)
    REJECT(count,-1,1);
    REJECT(buttons,0,SCE_CTRL_CIRCLE);
    REJECT(buttons,SCE_CTRL_CIRCLE|SCE_CTRL_CROSS,SCE_CTRL_CIRCLE);
    REJECT(mode,2,1);
    REJECT(menu,15,17);
    REJECT(choice[0],0,1);
    REJECT(choice[0],2,1);
    REJECT(packet[4],0,1);
    REJECT(packet[5],1,0);
    REJECT(connected,0,1);
    REJECT(cutscene,1,0);
    REJECT(host,1,0);
    REJECT(client,1,0);
    REJECT(demo,1,0);
    REJECT(cancel,16,32);
    REJECT(accept,32,64);
    REJECT(gamepad[8],0,32);
    REJECT(nupad[0x88],0,32);
    REJECT(nupad[0x88],96,32);
    memset(gamepad,0,sizeof ptr);
    check_unchanged();
    memcpy(gamepad,&ptr,sizeof ptr);
    timer=1.0f;
    update_picker();
    assert(observed==1.0f);
    process_cancel=0; timer=0.5f;
    update_picker();
    assert(choice[0]==1 && timer==0.5f);
    buttons=0; gamepad[8]=0; nupad[0x88]=0; timer=0.016f;
    update_picker();
    assert(choice[0]==2 && observed==0.016f);
    assert(!choice[1]);
    return 0;
}
