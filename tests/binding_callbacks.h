// Included only by tests/binding_check.c, after its CHECK macro.
// Exercise installed loader callbacks. The reference ELF remains inert data.
// Replace only game-side services with observations. No Android code is executed.
static struct {
    int menu, native_calls, native_index, resumes, sound_calls, draw_count;
    float sound;
    char *rows[4];
    int alpha[4];
} observed;

static int current_test_menu(void) { return observed.menu; }
static int test_yes(void) { return 1; }
static int test_no(void) { return 0; }
static void record_resume(int a,int b) { observed.resumes+=(a==1 && b==1)?1:1000; }
static void record_native(LanguageMenu *m) {
    ++observed.native_calls;
    observed.native_index=m->selected;
}
static void record_row(void *m,char *text,int alpha,int flags) {
    (void)m; (void)flags;
    if (observed.draw_count<4) {
        observed.rows[observed.draw_count]=text;
        observed.alpha[observed.draw_count]=alpha;
    }
    ++observed.draw_count;
}
static void draw_test_pause(LanguageMenu *m) {
    console_row(m,"Controller",128,0);
    console_row(m,"Help",255,0);
    console_row(m,"Extras",96,0);
    console_row(m,"Legal",255,0);
    console_row(m,"Quit",255,0);
}
static float sample_volume(void) { return .5f; }
static void record_sound(float gain) { ++observed.sound_calls; observed.sound=gain; }

static unsigned verify_menu_callbacks(FILE *log, MenuEntry *menus) {
    if (!menus || menus[2].update!=pause_update || menus[2].draw!=(uintptr_t)pause_draw ||
        menus[25].update!=options_update || menus[27].update!=cut_pause_update) {
        fputs("FAIL missing installed callbacks\n",log);
        return 1;
    }
    unsigned failed=0;
    static int one=1, zero=0, circle=0x20;
    static unsigned char opaque=255;
    static char *strings[1805]={[706]="Resume",[712]="Options",[731]="Effects"};
    static char **table=strings;
    observed.menu=2;
    hud_menu_id=current_test_menu;
    hud_strings=&table; hud_paused=&one; hud_cutscene=&zero;
    legend_text=NULL;
    draw_row=record_row;
    pause_api=(PauseBindings){
        .pause_draw=draw_test_pause,.pause_update=record_native,
        .options_update=record_native,.resume=record_resume,
        .controller=test_yes,.both_active=test_no,.demo=&zero,.alpha=&opaque
    };
    LanguageMenu m={0};
    ((NativeMenuDraw)menus[2].draw)(&m);
    CHECK(observed.draw_count==4 && observed.rows[0]==strings[706] &&
          observed.rows[1] && !strcmp(observed.rows[1],"Extras") &&
          observed.alpha[1]==96 && observed.rows[2]==strings[712] &&
          observed.rows[3] && !strcmp(observed.rows[3],"Quit"));
    CHECK(!drawing_pause);
    const int actions[]={0,2,1,4};
    for (int row=0;row<4;++row) {
        m.selected=row; m.accepted=0x40;
        menus[2].update(&m);
        CHECK(m.selected==row && observed.native_calls==row && observed.resumes==1);
        if (row) CHECK(observed.native_index==actions[row]);
    }
    m.selected=3; m.cancelled=0x20;
    menus[2].update(&m);
    CHECK(observed.resumes==2 && observed.native_calls==3 && m.selected==3);
    m.accepted=0;
    menus[2].update(&m);
    CHECK(observed.resumes==3 && observed.native_calls==3);
    pause_api.both_active=test_yes;
    menus[2].update(&m);
    CHECK(observed.resumes==3 && observed.native_calls==4);
    pause_api.both_active=test_no;
    observed.menu=25;
    set_sound=record_sound; get_sound=sample_volume;
    m=(LanguageMenu){.selected=1};
    int edge[2]={0x8000,0};
    memcpy((unsigned char *)&m+92,edge,sizeof edge);
    menus[25].update(&m);
    CHECK(observed.sound_calls==1 && observed.sound>.449f && observed.sound<.451f);
    CHECK(sound_level==9 && observed.native_calls==4);
    m.cancelled=0x20;
    menus[25].update(&m);
    CHECK(observed.sound_calls==1 && observed.native_calls==5 && m.selected==1);
    observed.menu=27; hud_cutscene=&one;
    cut_pause=(CutscenePause){.update=record_native,.cancel=&circle,.network=&zero};
    menus[27].update(&m);
    CHECK(observed.resumes==4 && observed.native_calls==5);
    m.cancelled=1;
    menus[27].update(&m);
    CHECK(observed.resumes==4 && observed.native_calls==6);
    fprintf(log,"MENU CALLBACKS rows=%d resumes=%d native=%d volume=%d failures=%u\n",
            observed.draw_count,observed.resumes,observed.native_calls,sound_level,failed);
    return failed;
}
