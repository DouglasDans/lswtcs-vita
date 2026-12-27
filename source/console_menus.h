#pragma once
#include "pause_focus.h"
#include "pause_hints.h"
#include "cutscene_pause.h"
#include "cutscene_choice.h"
#include "volume_display.h"
#include "option_rows.h"
#include "menu_cancel.h"
#include "extras_legend.h"
#include <stdio.h>

// Shared ABI with the language screen. The engine owns the menu stack.
typedef void (*NativeMenuDraw)(LanguageMenu *);
typedef struct {
    NativeMenuDraw pause_draw;
    MenuUpdate pause_update, options_update;
    void (*resume)(int, int);
    int (*both_active)(void);
    int (*controller)(void);
    void (*entry)(void *, char *, bool);
    const int *demo;
    const unsigned char *alpha;
} PauseBindings;
static PauseBindings pause_api;
static _Thread_local LanguageMenu *drawing_pause;
static _Thread_local unsigned pause_row;
static _Thread_local int pause_extras_alpha;
static bool pause_open_hints;
static bool pause_has_hints(void);

static bool console_single_player(void) {
    return hud_paused && *hud_paused && hud_strings && *hud_strings &&
        (*hud_strings)[706] && (*hud_strings)[712] && !*pause_api.demo &&
        !pause_api.both_active() && pause_api.controller();
}

static void pause_draw(LanguageMenu *menu) {
    if (!console_single_player()) {
        pause_api.pause_draw(menu);
        return;
    }
    drawing_pause = menu;
    pause_row = 0;
    pause_extras_alpha = -1;
    pause_api.pause_draw(menu);
    drawing_pause = NULL;
    if (storage_stop_draw && legend_text && hud_menu_id()==2) {
        char line[112];
        if (pause_focus_labels(line,sizeof line,*hud_strings,menu,pause_extras_alpha,
                               *storage_stop_draw,*pause_api.alpha))
            legend_text(line,0.0f,-0.88f,1.0f,0.31f,0.31f,0.31f,0,255,224,125,*pause_api.alpha);
    }
}

// Keep native alpha for restricted Extras and the game's context-specific
// quit label. Legal remains on the title screen.
static bool compose_pause_row(void *menu, char *text, int alpha, int flags) {
    if (!drawing_pause || menu != drawing_pause) return false;
    switch (pause_row++) {
        case 0: draw_row(menu, (*hud_strings)[706], *pause_api.alpha, 0); break;
        case 1: break;
        case 2:
            pause_extras_alpha = alpha;
            draw_row(menu, text, alpha, flags);
            draw_row(menu, (*hud_strings)[712], *pause_api.alpha, 0);
            if (pause_open_hints && (*storage_stop_draw ? pause_has_hints() : pause_five_rows(menu))) {
                char *label=(*hud_strings)[660];
                draw_row(menu,label && *label ? label : " ",*pause_api.alpha,0);
            }
            break;
        case 3: break;
        default: draw_row(menu, text, alpha, flags); break;
    }
    return true;
}

static void dispatch_pause_action(LanguageMenu *menu, int index) {
    int saved = menu->selected;
    menu->selected = index;
    pause_api.pause_update(menu);
    menu->selected = saved;
}

static void pause_update(LanguageMenu *menu) {
    if (!menu->accepted && !menu->cancelled) {
        pause_api.pause_update(menu);
        return;
    }
    int command=pause_choice(hud_menu_id(),console_single_player(),menu->selected,
                             menu->accepted,menu->cancelled,pause_open_hints && pause_five_rows(menu));
    if (command==PAUSE_NATIVE) pause_api.pause_update(menu);
    else if (command==PAUSE_RESUME) pause_api.resume(1,1);
    else if (command==PAUSE_HINTS && !*storage_stop_draw && pause_has_hints() && pause_hints_ready(menu)) {
        // The original Options callback opens 26 and plays the select sound.
        // Restore the input snapshot and leave the visible pause cursor intact.
        int selected=menu->selected;
        menu->selected=1;
        pause_api.options_update(menu);
        menu->selected=selected;
    }
    else if (command>=0) dispatch_pause_action(menu,command);
}

// Scale only the engine's effects bus. Never write to its save structure.
static void (*set_sound)(float);
static float (*get_sound)(void);
static float base_sound;
static int sound_level = 10;
static bool sound_initialized;

static void console_sound(float gain) {
    base_sound = gain;
    sound_initialized = true;
    set_sound(sound_gain(gain, sound_level));
}

static bool sound_available(void) {
    return set_sound && get_sound && hud_strings && *hud_strings && (*hud_strings)[731]
        && *(*hud_strings)[731] && strlen((*hud_strings)[731]) < 114 && pause_api.controller();
}

// Keep both native rows and their focus indices. Only the second call in
// Options may change its label. The volume action uses the same predicate.
static bool volume_enabled(void) {
    return sound_available() && hud_menu_id()==25 && !*pause_api.demo &&
           !pause_api.both_active();
}

static const char *const *option_left, *const *option_right;
static const unsigned char *music_locked;

// Called once after the second Options row, never during cursor measurement.
// DrawMenuEntryEx reads focus at +10. The input snapshot at +52 can be stale.
static void options_legend(const void *menu) {
    if (!menu || !music_locked || !storage_stop_draw || *storage_stop_draw ||
        !hud_cutscene || *hud_cutscene || !legend_text || !*pause_api.alpha) return;
    int16_t focus;
    memcpy(&focus,(const unsigned char *)menu+10,sizeof focus);
    if ((unsigned)focus>1) return;
    char **t=*hud_strings;
    char line[112];
    if (!t[727] || !*t[727]) return;
    if (focus==1 && t[832] && *t[832] && option_left && option_right &&
        *option_left && *option_right && **option_left && **option_right) {
        int n=snprintf(line,sizeof line,"%s%s  %s      %s  %s",
                       volume_can_step(sound_level,false) ? *option_left : "",
                       volume_can_step(sound_level,true) ? *option_right : "",
                       t[832],circle_label(),t[727]);
        if (n<=0 || (size_t)n>=sizeof line) return;
    } else {
        int change=focus==0 && !*music_locked && t[832] && *t[832] ? 832 : -1;
        if (!action_labels(line,sizeof line,t,change,727)) return;
    }
    legend_text(line,0.0f,-0.88f,1.0f,0.31f,0.31f,0.31f,0,255,224,125,*pause_api.alpha);
}

static void draw_option_at(uintptr_t site, void *menu, char *text, bool flag) {
    if (replace_control_row(site, set_sound != NULL) && volume_enabled()) {
        char label[128];
        if (volume_label(label,sizeof label,(*hud_strings)[731],sound_level)) {
            pause_api.entry(menu,label,flag);
            options_legend(menu);
            return;
        }
    }
    pause_api.entry(menu,text,flag);
}

static __attribute__((noinline)) void options_entry(void *menu, char *text, bool flag) {
    draw_option_at((uintptr_t)__builtin_return_address(0) - ui_base,menu,text,flag);
}

static void options_update(LanguageMenu *menu) {
    if (volume_row(menu->selected,menu->cancelled,volume_enabled())) {
        // Verified menu ABI. The engine fills these with the left/right edge masks.
        int direction[2];
        memcpy(direction, (const unsigned char *)menu + 92, sizeof direction);
        int next = sound_step(sound_level, direction[0], direction[1]);
        if (next != sound_level) {
            if (!sound_initialized) {
                base_sound = get_sound();
                sound_initialized = true;
            }
            sound_level = next;
            set_sound(sound_gain(base_sound, next));
        }
        return;
    }
    pause_api.options_update(menu);
}

typedef struct {
    NativeMenuDraw draw;
    MenuUpdate update;
    void (*prompt)(char *, char *, bool, bool);
    const int *cancel, *start, *network, *dropin;
    const unsigned char *const *players;
} CutscenePause;
static CutscenePause cut_pause;
static CutsceneChoice cut_choice;

static bool solo_scene(void) {
    return *hud_cutscene && !*cut_pause.network && !*pause_api.demo &&
           pause_api.controller() && !pause_api.both_active();
}

static void cut_pause_update(LanguageMenu *menu) {
    if (!menu->cancelled || !cutscene_resume(hud_menu_id(),solo_scene(),*hud_paused,
            *hud_cutscene,menu->cancelled,*cut_pause.cancel)) {
        cut_pause.update(menu);
        return;
    }
    // The native Resume row calls ResumeGame(1,1) at 0x196248..58.
    // Resume resets the menu stack, so leave the cursor and input untouched.
    pause_api.resume(1,1);
}

static void cut_pause_draw(LanguageMenu *menu) {
    cut_pause.draw(menu);
    if (!*hud_paused || hud_menu_id()!=27 || !solo_scene() || *cut_pause.cancel!=0x20) return;
    char line[112];
    if (cutscene_labels(line,sizeof line,*hud_strings,menu,&cut_choice,*storage_stop_draw,*pause_api.alpha))
        legend_text(line,0.0f,-0.88f,1.0f,0.31f,0.31f,0.31f,0,255,224,125,*pause_api.alpha);
}

static void cut_pause_prompt(char *glyph, char *label, bool active, bool alternate) {
    // Only replace the native cue for skippable scenes. DoInput checks the
    // active player and drop-in context before START can open menu 27.
    if (*hud_cutscene && cutscene_start(glyph,hud_menu_id(),solo_scene(),*hud_paused,
                                       true,alternate,*cut_pause.start)) {
        const unsigned char *player=cut_pause.players[0];
        if (player && (player[0x1fc]&0x80) &&
            (*cut_pause.dropin==-1 || *cut_pause.dropin!=(int8_t)player[0x7b1])) {
            static char start[]="START";
            legend_text(start,0.80f,0.84f,1.0f,0.26f,0.26f,0.26f,0,255,224,125,192);
            return;
        }
    }
    cut_pause.prompt(glyph,label,active,alternate);
}

static void install_cut_pause(so_module *module, MenuEntry *entry) {
    uintptr_t base=module->text_base;
    if (!hud_cutscene || entry->id!=27 || entry->draw!=base+0x19607c ||
        (uintptr_t)entry->update!=base+0x196170 ||
        *(const uint32_t *)(base+0x196484)!=0xe5940064 ||
        *(const uint32_t *)(base+0x196258)!=0xeafee7c5) return;
    CutscenePause c={
        (NativeMenuDraw)entry->draw,entry->update,draw_prompt,
        (void *)so_symbol(module,"GAMEPAD_MENUCANCEL"), (void *)so_symbol(module,"GAMEPAD_START"),
        (void *)so_symbol(module,"NetPaused"), (void *)so_symbol(module,"LEGOCONTEXT_DROPIN"),
        (void *)so_symbol(module,"Player")
    };
    if (!c.cancel || !c.network) return;
    cut_pause=c;
    uintptr_t viewer=so_symbol(module,"_Z21CutScenePlayer_Activev");
    uintptr_t level=so_symbol(module,"pausecut_skip_to_level");
    uintptr_t gameplay=so_symbol(module,"pausecut_skip_to_gameplay");
    if (viewer==base+0x4a8bbc && level==base+0x646e18 && gameplay==base+0x699528 &&
        *(const uint32_t *)(base+0x1960c0)==0xebfee85e &&
        *(const uint32_t *)(base+0x196104)==0xe1900002 &&
        *(const uint32_t *)(base+0x19639c)==0x0a00004a &&
        *(const uint32_t *)(base+0x1964dc)==0xe3a00032)
        cut_choice=(CutsceneChoice){(int (*)(void))viewer,(const int *)level,(const unsigned char *)gameplay};
    entry->update=cut_pause_update;
    if (legend_text && storage_stop_draw) entry->draw=(uintptr_t)cut_pause_draw;
    if (legend_text && c.start && c.players && c.dropin && (uintptr_t)c.prompt==base+0x46e4d4 &&
        *(const uint32_t *)(base+0x46e954)==0xeaf3c0b9 &&
        *(const uint32_t *)(base+0x49a9dc)==0xebf2d2d5)
        draw_prompt=cut_pause_prompt;
}

static struct {
    NativeMenuDraw draw;
    const uint32_t *owned;
    const int *bonus;
    ExtraFlags flags;
} extras_api;

static void extras_draw(LanguageMenu *menu) {
    extras_api.draw(menu);
    if (!menu || *storage_stop_draw || !*pause_api.alpha || *hud_cutscene ||
        hud_menu_id()!=5 || !console_single_player() || !storage_local()) return;
    // Read the visible cursor, not the input snapshot from the preceding frame.
    int16_t focus;
    memcpy(&focus,(const unsigned char *)menu+10,sizeof focus);
    char line[112];
    if (extras_legend(line,sizeof line,*hud_strings,focus,extras_api.owned,
                      *extras_api.bonus,extras_api.flags))
        legend_text(line,0.0f,-0.88f,1.0f,0.31f,0.31f,0.31f,0,255,224,125,*pause_api.alpha);
}

static void install_extras_legend(so_module *module, MenuEntry *entry) {
    uintptr_t base=module->text_base;
    if (!legend_text || !storage_stop_draw || !hud_cutscene || entry->id!=5 ||
        entry->draw!=base+0x191f50 || entry->update!=extras_cancel_update ||
        (uintptr_t)original_cancel_update[5]!=base+0x191e38 ||
        *(const uint32_t *)(base+0x191e70)!=0xe3a01b1f ||
        *(const uint32_t *)(base+0x191e9c)!=0xe3a01602 ||
        *(const uint32_t *)(base+0x191ec0)!=0xebfef86c ||
        *(const uint32_t *)(base+0x192018)!=0xe356002c) return;
    uintptr_t game=so_symbol(module,"Game"), bonus=so_symbol(module,"BonusArea");
    uintptr_t flags=so_symbol(module,"_Z16Cheat_CheckFlagsij");
    if (game!=base+0x6995b0 || bonus!=base+0x811494 || flags!=base+0x4ea038) return;
    extras_api.draw=(NativeMenuDraw)entry->draw;
    extras_api.owned=(const uint32_t *)(game+31744);
    extras_api.bonus=(const int *)bonus;
    extras_api.flags=(ExtraFlags)flags;
    entry->draw=(uintptr_t)extras_draw;
}

static void install_pause_menu(so_module *module) {
    MenuEntry *menus = (void *)so_symbol(module, "GameMenuInfo");
    install_menu_cancel(module,menus);
    if (!menus || !draw_row || !hud_menu_id || !hud_paused || !hud_strings ||
        !hud_slot(module, (uintptr_t)console_row)) return;
    MenuEntry *pause = &menus[2], *options = &menus[25];
    if (pause->id != 2 || options->id != 25 ||
        pause->draw != module->text_base + 0x1946f0 ||
        (uintptr_t)pause->update != module->text_base + 0x194a60 ||
        options->draw != module->text_base + 0x195dcc ||
        (uintptr_t)options->update != module->text_base + 0x195f8c) return;
    pause_api = (PauseBindings){
        (NativeMenuDraw)pause->draw,
        pause->update, options->update,
        (void *)so_symbol(module, "_Z10ResumeGameii"),
        (void *)so_symbol(module, "_Z18Players_BothActivev"),
        (void *)so_symbol(module, "TestForController"),
        (void *)so_symbol(module, "_Z17GameDrawMenuEntryP6MENU_sPcb"),
        (void *)so_symbol(module, "GAMEDEMO"), (void *)so_symbol(module, "MenuA")
    };
    if (!pause_api.resume || !pause_api.both_active || !pause_api.controller ||
        !pause_api.entry || !pause_api.demo || !pause_api.alpha) return;
    uintptr_t sound = so_symbol(module,"SetSoundVolume");
    uintptr_t gain = so_symbol(module,"GetSoundVolume");
    uintptr_t *sound_slot = hud_slot(module,sound);
    if (sound_slot && sound == module->text_base+0x2e7bcc &&
        gain == module->text_base+0x2e7be0) {
        set_sound = (void *)sound;
        get_sound = (void *)gain;
        *sound_slot = (uintptr_t)console_sound;
    }
    pause->draw = (uintptr_t)pause_draw;
    pause->update = pause_update;
    install_extras_legend(module,&menus[5]);
    install_cut_pause(module,&menus[27]);
    uintptr_t *entry_slot = hud_slot(module,(uintptr_t)pause_api.entry);
    if (entry_slot && ui_base==module->text_base && set_sound && get_sound &&
        *(const uint32_t *)(ui_base+0x195f34)==0xebfee85b) {
        *entry_slot = (uintptr_t)options_entry;
        options->update = options_update;
        // Native music toggle (0x195fd0) is disabled while g_StopAllMusic is set.
        uintptr_t lock=so_symbol(module,"g_StopAllMusic");
        if (lock==ui_base+0x7f7b71 && *(const uint32_t *)(ui_base+0x195fd0)==0xe5d00000 &&
            *(const uint32_t *)(ui_base+0x195fa4)==0xeafee833) {
            music_locked=(const unsigned char *)lock;
            option_left=(void *)so_symbol(module,"ASCII_LEFT");
            option_right=(void *)so_symbol(module,"ASCII_RIGHT");
        }
    }
}

#include "portrait_hints.h"
#include "manual_hints.h"

// Only menu 26 uses this private index. In-level hints keep their direct
// display bits even while the browser is open or rendering a transition.
static ManualHints manual_catalog;
static const int *manual_column;
static int manual_cursor[2];
static void (*manual_back)(void);
static void (*manual_text)(char *,float,float,float,float,float,float,
                           int,int,int,int,float,int,int,int,int);

static bool pause_has_hints(void) {
    char **t=*hud_strings;
    if (!manual_column || *hud_cutscene || !storage_local() || !t || !t[660] || !*t[660] ||
        !t[727] || !*t[727]) return false;
    uint16_t ids[54];
    return manual_items(&manual_catalog,t,*manual_column,ids)>0;
}

static void manual_update(LanguageMenu *menu) {
    if (menu->cancelled) {
        manual_back();
        return;
    }
    int column=*manual_column;
    uint16_t ids[54];
    int count=manual_items(&manual_catalog,*hud_strings,column,ids);
    if (!count) return;
    // The original Up/Down fields include the game's own button repeat.
    int direction[2];
    memcpy(direction,(const unsigned char *)menu+0x54,sizeof direction);
    manual_cursor[column]=manual_move(manual_cursor[column],count,direction[0],direction[1]);
}

static void manual_draw(LanguageMenu *menu) {
    (void)menu;
    if (*storage_stop_draw || !*menu_alpha || !*hud_strings || hud_menu_id()!=26) return;
    int column=*manual_column;
    char **t=*hud_strings;
    uint16_t ids[54];
    int count=manual_items(&manual_catalog,t,column,ids);
    if (count) {
        int selected=manual_move(manual_cursor[column],count,0,0);
        char heading[112];
        int n=snprintf(heading,sizeof heading,"%s   %d / %d",t[660]?t[660]:"",selected+1,count);
        if (n>0 && (size_t)n<sizeof heading)
            legend_text(heading,0,0.74f,1,0.4f,0.4f,0.4f,0,255,224,125,*menu_alpha);
        // Native font cells 21 and 20. Show only available directions.
        if (face_font_ready && selected>0)
            legend_text("\xc2\xac",0.91f,0.48f,1,0.24f,0.24f,0.24f,0,255,224,125,*menu_alpha);
        if (face_font_ready && selected+1<count)
            legend_text("\xc2\xa3",0.91f,-0.60f,1,0.24f,0.24f,0.24f,0,255,224,125,*menu_alpha);
        int first=selected/4*4;
        for (int i=first;i<count && i<first+4;++i) {
            int focus=i==selected;
            manual_text(t[ids[i]],0,0.48f-0.36f*(i-first),1,0.36f,0.36f,0.36f,
                        0,255,focus?224:255,focus?125:255,1.72f,3,0,0,*menu_alpha);
        }
    }
    char back[112];
    if (action_labels(back,sizeof back,t,-1,727))
        legend_text(back,0,-0.88f,1,0.31f,0.31f,0.31f,0,255,224,125,*menu_alpha);
}

static void install_manual_hints(so_module *module,const unsigned char *table,size_t bytes) {
    uintptr_t base=module->text_base;
    MenuEntry *entries=(void *)so_symbol(module,"GameMenuInfo");
    uintptr_t column=so_symbol(module,"_ZN20MechInputTouchSystem17s_baseControlModeE");
    uintptr_t text=so_symbol(module,"SmartTextEx"), back=so_symbol(module,"BackupMenu");
    if (!entries || !legend_text || !hud_menu_id || !hud_strings || !menu_alpha ||
        !storage_stop_draw || column!=base+0x657d9c || text!=base+0x3f2c60 ||
        back!=base+0x3f524c || entries[26].id!=26 || entries[26].draw!=base+0x29ee7c ||
        (uintptr_t)entries[26].update!=base+0x29ec98 ||
        *(const uint32_t *)(base+0x29ede4)!=0xe317003c ||
        *(const uint32_t *)(base+0x29ed78)!=0xe317002c ||
        !manual_index(&manual_catalog,table,bytes)) return;
    manual_column=(const int *)column;
    manual_text=(void *)text;
    manual_back=(void *)back;
    entries[26].draw=(uintptr_t)manual_draw;
    entries[26].update=manual_update;
    pause_open_hints=hud_cutscene && storage_input.connected &&
        *(const uint32_t *)(base+0x195fb8)==0xe3500001 &&
        *(const uint32_t *)(base+0x19600c)==0xe3a0001a &&
        *(const uint32_t *)(base+0x196018)==0xebfee183;
}

static void install_direct_hints(so_module *module) {
    uintptr_t address = so_symbol(module, "Hints_LSW");
    if (!address) return;
    for (int i = 0; i < module->num_dynsym; ++i) {
        const Elf32_Sym *s = &module->dynsym[i];
        if (module->text_base + s->st_value == address && s->st_size == 55*36) {
            uintptr_t base=module->text_base;
            if (address==base+0x652b84)
                install_manual_hints(module,(const unsigned char *)address,s->st_size);
            direct_hints((unsigned char *)address, s->st_size);
            if (address == base + 0x652b84 &&
                remove_portrait_pulses((unsigned char *)address,s->st_size,base+0x29e6f0)) {
                uintptr_t connected=so_symbol(module,"Controller_IsConnected");
                uintptr_t column=so_symbol(module,"_ZN20MechInputTouchSystem17s_baseControlModeE");
                if (connected==base+0x166948 && column==base+0x657d9c &&
                    *(const uint32_t *)(base+0x29dc50)==0x03800040 &&
                    *(const uint32_t *)(base+0x4f029c)==0xe20000bd)
                    install_portrait_hints((unsigned char *)address,s->st_size,base,
                                           (int (*)(void))connected,(const int *)column,hud_strings);
            }
            return;
        }
    }
}
