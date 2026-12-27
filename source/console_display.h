#pragma once
#include "console_hud.h"
#include "controller_ui.h"
#include "context_prompts.h"
#include "minikit_legend.h"
#include "console_flow.h"
#include "console_start.h"
#include "console_hints.h"
#include "story_text.h"

// The Android 2.0.2.02 loader resolves these display functions before startup.
// Keep the gamepad status, button actions and menu row indices untouched.
static void (*draw_prompt)(char *, char *, bool, bool);
static void (*draw_row)(void *, char *, int, int);
static int (*hud_menu_id)(void);
static const int *hud_paused, *hud_cutscene;
static const short *connected_index;
static char ***hud_strings;

static int (*ui_controller)(void);
static void (*open_menu)(int, int, int);
static MenuUpdate original_main_update;
static const int *load_in_progress;
static const unsigned char *menu_alpha;
static uintptr_t ui_base;
static void (*native_ring)(float, float, float, float, float, int, float, float, void *);
static uintptr_t (*legend_text)(char *, float, float, float, float, float, float,
                                int, int, int, int, int);

#include "storage_display.h"
#include "dialog_legend.h"
#include "mission_ui.h"

typedef struct {
    const unsigned char *packet, *menus;
    const int *level, *quit, *cancel;
    const uintptr_t *handler;
} CantinaDisplay;
static CantinaDisplay cantina;
static BonusDisplay bonus_display;
#include "chapter_ui.h"
static KitDisplay kit_display;

static bool kit_controls_active(void) {
    return kit_display.wait && !*hud_cutscene && storage_local() &&
           kit_controls(&kit_display,*hud_strings,*hud_paused,*storage_stop_draw);
}

static bool cantina_back_available(void) {
    if (!cantina.handler || *cantina.quit || *hud_paused || *storage_stop_draw ||
        *cantina.cancel!=0x20 || !cantina.packet[4] || cantina.packet[5] ||
        (unsigned)*cantina.level>=10 || !*hud_strings) return false;
    // UpdateMenu ignores Cancel while blocked or during an opening transition.
    const unsigned char *menu=cantina.menus+*cantina.level*0x268c;
    float active, elapsed, duration;
    int blocked;
    memcpy(&active,menu+4,4);
    memcpy(&elapsed,menu+0x18,4);
    memcpy(&duration,menu+0x1c,4);
    memcpy(&blocked,menu+0xd8,4);
    if (blocked || !(active>0) || !(elapsed>=duration)) return false;
    uintptr_t handler=*cantina.handler-ui_base;
    if (handler!=0x2aec58 && handler!=0x2b21f4 && handler!=0x2b0a9c) return false;
    char *label=(*hud_strings)[handler==0x2aec58 ? 709 : 727];
    return label && *label;
}

static bool main_options_ready(void) {
    return original_main_update && hud_strings && *hud_strings && (*hud_strings)[712] &&
           *(*hud_strings)[712] && !*load_in_progress && ui_controller();
}

#include "title_legal.h"
#include "title_actions.h"

static TitleActions title_actions;

static bool draw_title_actions(uintptr_t site, const void *menu, const char *legal, int alpha) {
    if (site!=0x192f48 || !title_actions.level || !menu || alpha<=0 ||
        *storage_stop_draw || *hud_paused || *hud_cutscene || !title_legal_ready() ||
        !title_three_rows(menu) || !storage_local()) return false;
    char line[112];
    if (!title_action_labels(line,sizeof line,&title_actions,menu,*hud_strings,legal)) return false;
    // The plain-text fallback spells out Triangle, which needs more room.
    float scale=face_font_ready ? 0.27f : 0.25f;
    legend_text(line,0.0f,-0.88f,1.0f,scale,scale,scale,0,255,224,125,alpha);
    return true;
}

static void console_main_update(LanguageMenu *menu) {
    if (title_legal_update(menu)) return;
    // The otherwise disabled controller status row opens Options.
    if (menu->accepted && main_options_action(hud_menu_id(), menu->selected,
            menu->accepted, menu->cancelled, main_options_ready())) {
        open_menu(25, -1, -1);
        return;
    }
    original_main_update(menu);
}

static __attribute__((noinline)) void console_ring(float x, float y, float r, float aspect,
        float scale, int color, float width, float depth, void *material) {
    uintptr_t site = (uintptr_t)__builtin_return_address(0) - ui_base;
    if (touch_ring_site(site) && ui_controller()) return;
    native_ring(x, y, r, aspect, scale, color, width, depth, material);
}

// The Android function is a checked, empty DrawPlayerIconPrompts stub. Use
// the game's own visibility conditions and localized action IDs at each call.
static __attribute__((noinline)) void console_legend(int active, int select_id, float alpha, int unused,
        int back_id, int option, int state, int partner, int partner_id,
        float partner_alpha, int a, int b, int c, int d) {
    (void)unused; (void)option; (void)state; (void)partner_id;
    (void)partner_alpha; (void)a; (void)b; (void)c; (void)d;
    if (!(alpha > 0.0f) || *hud_cutscene || !ui_controller()) return;
    char line[112];
    int menu = hud_menu_id();
    uintptr_t site = (uintptr_t)__builtin_return_address(0) - ui_base;
    if (menu==14 && site==0x195d78 && active && !partner && select_id==-1 &&
        back_id==709 && alpha==1.0f && kit_controls_active()) {
        if (kit_labels(line,sizeof line,&kit_display,*hud_strings))
            legend_text(line,0.0f,-0.88f,1.0f,0.31f,0.31f,0.31f,0,255,224,125,255);
        return;
    }
    if (menu==8 && site==0x1764dc && active && !partner && select_id==726 &&
        back_id==709 && alpha==1.0f && mission_labels(line,sizeof line,*hud_strings)) {
        legend_text(line,0.0f,-0.88f,1.0f,0.28f,0.28f,0.28f,0,255,224,125,255);
        return;
    }
    if ((active && !partner && select_id==726 && back_id==727 && alpha==1.0f &&
         ((menu==15 && site==0x22b168 && chapter_unfinished()) ||
          (menu==18 && site==0x229a24 && episode_closed())) &&
         action_labels(line,sizeof line,*hud_strings,-1,727)) ||
        bonus_legend(line,sizeof line,*hud_strings,site,menu,active,partner,select_id,
                     back_id,alpha,&bonus_display) ||
        (menu==13 && cantina_back_available() &&
         cantina_back_only(line,sizeof line,*hud_strings,site,menu,active,partner,select_id,back_id,alpha))) {
        legend_text(line,0.0f,-0.88f,1.0f,0.31f,0.31f,0.31f,0,255,224,125,255);
        return;
    }
    if (status_legend(line, sizeof line, *hud_strings, site, menu, active, partner, select_id, back_id) ||
        controller_legend(line, sizeof line, *hud_strings, menu, active, partner, select_id, back_id)) {
        int opacity = alpha >= 1.0f ? 255 : (int)(alpha * 255.0f);
        legend_text(line, 0.0f, -0.88f, 1.0f, 0.31f, 0.31f, 0.31f, 0, 255, 224, 125, opacity);
    }
}

typedef uintptr_t (*LoadTextFn)(unsigned char *, unsigned char **, char **, int);
static LoadTextFn load_text;

static uintptr_t console_load_text(unsigned char *path, unsigned char **arena, char **table, int count) {
    unsigned char *before = arena ? *arena : NULL;
    uintptr_t result = load_text(path, arena, table, count);
    if (before && *arena && *arena != before && hud_strings && *hud_strings == table) {
        story_text((const char *)path, table, count);
        apply_console_hints((const char *)path, table, count);
        format_primary_hints((const char *)path, table, count);
    }
    return result;
}

static bool confirm_back_ready;
static const unsigned char *results_packet;
static int (*results_connected)(void);

static void console_prompt(char *glyph, char *label, bool active, bool alternate) {
    int menu = hud_menu_id();
    if (hide_nav_arrow(glyph, menu, *hud_cutscene != 0)) return;
    bool controller = ui_controller && ui_controller();
    if (hide_virtual_arrow(glyph, menu, *hud_cutscene != 0, controller)) return;
    if (menu==14 && controller && glyph && !strcmp(glyph,"<<") && kit_controls_active()) return;
    if (menu==1024 && controller && results_connected &&
        hide_status_arrow(glyph,menu,results_connected(),*hud_paused,*hud_cutscene,results_packet)) return;
    if (menu==13 && hide_cantina_arrow(glyph,menu,controller,*hud_cutscene!=0,cantina_back_available())) return;
    if (menu==1005 && controller && glyph && !strcmp(glyph,"<<") && no_data_ready()) return;
    bool storage_ready = menu >= 1000 && menu <= 1017 && original_storage[menu - 1000] &&
                         !*storage_stop_draw && *menu_alpha && *hud_strings;
    if (hide_dialog_arrow(glyph, menu, controller, *hud_cutscene != 0,
                          confirm_back_ready, storage_ready)) return;
    if (!hide_mobile_prompt(glyph, *hud_paused != 0, *hud_cutscene != 0, menu))
        draw_prompt(glyph, label, active, alternate);
}

static bool compose_pause_row(void *, char *, int, int);

static __attribute__((noinline)) void console_row(void *menu, char *text, int alpha, int flags) {
    if (compose_pause_row(menu, text, alpha, flags)) return;
    uintptr_t site = (uintptr_t)__builtin_return_address(0) - ui_base;
    if (draw_title_actions(site,menu,text,alpha)) return;
    if (title_legal_row(site, menu, text, alpha)) return;
    static char spacer[] = " ";
    if (*hud_strings && *connected_index >= 0 && *connected_index < 1805 &&
        text && text == (*hud_strings)[*connected_index]) {
        int menu_id = hud_menu_id();
        if (menu_id == 1 && main_options_ready()) {
            text = (*hud_strings)[712];
            alpha = *menu_alpha;
        } else if (hide_connection_row(text, (*hud_strings)[*connected_index], *hud_paused != 0, menu_id)) {
            text = spacer;
        }
    }
    draw_row(menu, text, alpha, flags);
}

static void install_console_display(so_module *module) {
    // Both title renderers reference the same localized ID through the GOT.
    const uintptr_t touch = so_symbol(module, "tTOUCHTOSTART");
    const uintptr_t start = so_symbol(module, "tPRESSTHESTARTBUTTON");
    for (int i = 0; i < module->num_reldyn; ++i) {
        const Elf32_Rel *rel = &module->reldyn[i];
        if (ELF32_R_TYPE(rel->r_info) != R_ARM_GLOB_DAT) continue;
        uintptr_t *slot = (uintptr_t *)(module->text_base + rel->r_offset);
        if (console_start_slot(slot, true, touch, start)) break;
    }

    hud_menu_id = (void *)so_symbol(module, "_Z9GetMenuIDv");
    hud_paused = (void *)so_symbol(module, "Paused");
    hud_cutscene = (void *)so_symbol(module, "CUTSTOPGAME");
    connected_index = (void *)so_symbol(module, "tCONTROLLERCONNECTED");
    hud_strings = (void *)so_symbol(module, "TTab");
    draw_prompt = (void *)so_symbol(module, "_Z15DrawTouchPromptPcS_bb");
    draw_row = (void *)so_symbol(module, "DrawMenuEntryEx");
    load_text = (LoadTextFn)so_symbol(module, "_Z24Text_LoadAndFixUpStringsPhPS_PPci");
    if (!hud_menu_id || !hud_paused) return;
    ui_base = module->text_base;
    ui_controller = (void *)so_symbol(module, "TestForController");
    native_ring = (void *)so_symbol(module, "_Z18RndrUnfilledCirclefffffiffP7numtl_s");
    legend_text = (void *)so_symbol(module, "Text3DEx");
    uintptr_t prompts = so_symbol(module, "_Z21DrawPlayerIconPromptsiifiiiiiifiiii");
    bool row_installed = false, legend_installed = false;
    for (int i = 0; i < module->num_relplt; ++i) {
        Elf32_Rel *rel = &module->relplt[i];
        if (ELF32_R_TYPE(rel->r_info) != R_ARM_JUMP_SLOT) continue;
        uintptr_t *slot = (uintptr_t *)(module->text_base + rel->r_offset);
        if (load_text && hud_strings && *slot == (uintptr_t)load_text)
            *slot = (uintptr_t)console_load_text;
        if (draw_prompt && hud_cutscene && *slot == (uintptr_t)draw_prompt)
            *slot = (uintptr_t)console_prompt;
        if (draw_row && hud_strings && connected_index && *slot == (uintptr_t)draw_row) {
            *slot = (uintptr_t)console_row;
            row_installed = true;
        }
        if (ui_controller && native_ring && *slot == (uintptr_t)native_ring)
            *slot = (uintptr_t)console_ring;
        if (ui_controller && hud_strings && hud_cutscene && legend_text &&
            prompts == ui_base + 0x1b9a00 && *slot == prompts &&
            *(const uint32_t *)prompts == 0xe12fff1e) {
            *slot = (uintptr_t)console_legend;
            legend_installed = true;
        }
    }

    MenuEntry *menus = (void *)so_symbol(module, "GameMenuInfo");
    if (legend_installed && menus && menus[16].id==16 &&
        menus[16].draw==ui_base+0x22bbd0 && (uintptr_t)menus[16].update==ui_base+0x22b280 &&
        *(const uint32_t *)(ui_base+0x22b76c)==0xe1d00adf &&
        *(const uint32_t *)(ui_base+0x22b78c)==0xe5d1107b &&
        *(const uint32_t *)(ui_base+0x22b790)==0xe3110001 &&
        *(const uint32_t *)(ui_base+0x22bea4)==0xebfc8b00 &&
        *(const uint32_t *)(ui_base+0x22beb8)==0x3eaa7efa) {
        BonusDisplay b={
            .arcade=(void *)so_symbol(module,"bonusmodearcade"),
            .level=(void *)so_symbol(module,"hub_new_level"),
            .level_count=(void *)so_symbol(module,"LEVELCOUNT"),
            .area_count=(void *)so_symbol(module,"AREACOUNT"),
            .levels=(void *)so_symbol(module,"LDataList"),
            .areas=(void *)so_symbol(module,"ADataList")
        };
        if (b.arcade && b.level && b.level_count && b.area_count && b.levels && b.areas)
            bonus_display=b;
    }
    open_menu = (void *)so_symbol(module, "NewMenu");
    load_in_progress = (void *)so_symbol(module, "MenuLoadOccurred");
    menu_alpha = (void *)so_symbol(module, "MenuA");
    install_storage_display(module);
    if (bonus_display.arcade && storage_input.connected && menus &&
        menus[15].id==15 && menus[15].draw==ui_base+0x22ae90 &&
        (uintptr_t)menus[15].update==ui_base+0x22a58c &&
        menus[18].id==18 && menus[18].draw==ui_base+0x229808 &&
        (uintptr_t)menus[18].update==ui_base+0x228b48 &&
        *(const uint32_t *)(ui_base+0x228ca4)==0xe1100001 &&
        *(const uint32_t *)(ui_base+0x228cc0)==0xe1120001 &&
        *(const uint32_t *)(ui_base+0x228df0)==0xe1d110f4 &&
        *(const uint32_t *)(ui_base+0x228df8)==0xe7d00101 &&
        *(const uint32_t *)(ui_base+0x229a20)==0xebfc9421 &&
        *(const uint32_t *)(ui_base+0x22a78c)==0xe116000e &&
        *(const uint32_t *)(ui_base+0x22a7b0)==0xe1160000 &&
        *(const uint32_t *)(ui_base+0x22ac24)==0xe307182d &&
        *(const uint32_t *)(ui_base+0x22ac58)==0xe307182d &&
        *(const uint32_t *)(ui_base+0x22b164)==0xebfc8e50 &&
        *(const uint32_t *)(ui_base+0x22b4fc)==0xe113000c &&
        *(const uint32_t *)(ui_base+0x22b528)==0xe113000a &&
        *(const uint32_t *)(ui_base+0x22bb2c)==0x00490348) {
        ChapterUI c={
            menus[15].update,menus[16].update,menus[18].update,
            (void *)so_symbol(module,"GamePad"),(void *)so_symbol(module,"MenuPacket"),
            (void *)so_symbol(module,"selectmodemode"),(void *)(ui_base+0x6bb718),
            (void *)so_symbol(module,"episodesmode"),(void *)so_symbol(module,"hub_selectmode"),
            (void *)(ui_base+0x6995b0+0x782d),(void *)so_symbol(module,"GAMEDEMO"),
            (void *)so_symbol(module,"_Z18Players_BothActivev"),
            (void *)so_symbol(module,"i_episodes"),(void *)so_symbol(module,"EPISODECOUNT"),
            (void *)so_symbol(module,"EDataList"),(void *)so_symbol(module,"Game_AreaSave")
        };
        if ((uintptr_t)c.pad==ui_base+0x814814 && (uintptr_t)c.packet==ui_base+0x699534 &&
            so_symbol(module,"Game")==ui_base+0x6995b0 && c.mode_phase && c.episode_phase &&
            c.focus && c.demo && c.both_active && c.episode_index && c.episode_count &&
            c.episodes && c.area_save) {
            chapters=c;
            menus[15].update=mode_update;
            menus[16].update=bonus_update;
            menus[18].update=episode_update;
        }
    }
    if (legend_installed && storage_input.connected && menus && menus[8].id==8 &&
        menus[8].draw==ui_base+0x175f94 && (uintptr_t)menus[8].update==ui_base+0x1758e0 &&
        *(const uint32_t *)(ui_base+0x175968)==0xe5970000 &&
        *(const uint32_t *)(ui_base+0x175afc)==0xe5d410f5 &&
        *(const uint32_t *)(ui_base+0x175d6c)==0xe5d0101c &&
        *(const uint32_t *)(ui_base+0x175f1c)==0x005236b8 &&
        *(const uint32_t *)(ui_base+0x1764d8)==0xebff6173) {
        MissionUI u={
            menus[8].update,(void *)so_symbol(module,"GamePad"),(void *)so_symbol(module,"MenuPacket"),
            (void *)so_symbol(module,"MissionSys"),(void *)(ui_base+0x699210),
            (void *)so_symbol(module,"GAMEPAD_TOGGLELEFT"),(void *)so_symbol(module,"GAMEPAD_TOGGLERIGHT"),
            (void *)so_symbol(module,"GAMEDEMO"),(void *)so_symbol(module,"_Z18Players_BothActivev")
        };
        if ((uintptr_t)u.pad==ui_base+0x814814 && (uintptr_t)u.packet==ui_base+0x699534 &&
            (uintptr_t)u.system==ui_base+0x83cf8c && u.left && u.right && u.demo && u.both_active) {
            mission_ui=u;
            menus[8].update=mission_update;
        }
    }
    // The viewer's menu callback branches directly to Hub_UpdateKit.
    // Its current area is the word at +0x1c in the private viewer state.
    if (legend_installed && storage_input.connected && storage_stop_draw &&
        menus && menus[14].id==14 && menus[14].draw==ui_base+0x195c84 &&
        (uintptr_t)menus[14].update==ui_base+0x195dc4 &&
        *(const uint32_t *)(ui_base+0x195d74)==0xebfee34c &&
        *(const uint32_t *)(ui_base+0x195dc4)==0xeafee91a &&
        so_symbol(module,"_Z13Hub_UpdateKitv")==ui_base+0x221ca8 &&
        *(const uint32_t *)(ui_base+0x221fb0)==0x00499900 &&
        *(const uint32_t *)(ui_base+0x221e0c)==0xe59e201c &&
        *(const uint32_t *)(ui_base+0x221e70)==0xe3170010 &&
        *(const uint32_t *)(ui_base+0x221f3c)==0xebfcb2cb) {
        KitDisplay k={
            (void *)so_symbol(module,"MenuPacket"),(void *)so_symbol(module,"hub_minikitviewer_movewait"),
            (void *)so_symbol(module,"GAMEPAD_TOGGLELEFT"),(void *)so_symbol(module,"GAMEPAD_TOGGLERIGHT"),
            (void *)so_symbol(module,"AREACOUNT"),(void *)(ui_base+0x6bb72c),
            (void *)so_symbol(module,"ADataList"),(void *)so_symbol(module,"tEXIT")
        };
        if (k.packet && k.wait && k.left && k.right && k.count && k.areas && k.exit_id)
            kit_display=k;
    }
    uintptr_t packet=so_symbol(module,"StatusPacket");
    uintptr_t connected=so_symbol(module,"Controller_IsConnected");
    if (legend_installed && packet==ui_base+0x698bdc && connected==ui_base+0x166948 &&
        *(const uint32_t *)(ui_base+0x26475c)==0xe3a00b01 &&
        *(const uint32_t *)(ui_base+0x264bd0)==0xebfba7b5) {
        results_packet=(const unsigned char *)packet;
        results_connected=(int (*)(void))connected;
    }
    // 0x2b6060 resolves the handler table at 0x6cdea8. DrawShopPrompts
    // reads its +0x44 field. UpdateShop handles Cancel at 0x2b4050.
    if (legend_installed && storage_stop_draw && menus && menus[13].id==13 &&
        menus[13].draw==ui_base+0x1959a8 && (uintptr_t)menus[13].update==ui_base+0x195a7c &&
        *(const uint32_t *)(ui_base+0x2b6388)==0x00417e40 &&
        *(const uint32_t *)(ui_base+0x2b4050)==0xe5941068 &&
        *(const uint32_t *)(ui_base+0x2b62e8)==0xeeb50a00 &&
        *(const uint32_t *)(ui_base+0x2b637c)==0xebfa61ca) {
        CantinaDisplay c={
            (void *)so_symbol(module,"MenuPacket"), (void *)so_symbol(module,"GameMenu"),
            (void *)so_symbol(module,"GameMenuLevel"), (void *)so_symbol(module,"shop_quit"),
            (void *)so_symbol(module,"GAMEPAD_MENUCANCEL"), (void *)(ui_base+0x6cdeec)
        };
        if (c.packet && c.menus && c.level && c.quit && c.cancel) cantina=c;
    }
    confirm_back_ready = menus && menus[3].id == 3 && menus[3].draw == ui_base + 0x194f4c &&
                         (uintptr_t)menus[3].update == ui_base + 0x1950c4 &&
                         *(const uint32_t *)(ui_base + 0x195128) == 0xe5900068 &&
                         *(const uint32_t *)(ui_base + 0x195134) == 0xebfeebcf;
    // Both dialogs take Select from +0x64 and Back from +0x68. The native
    // exit handler owns both its two-row and three-row variants.
    if (confirm_back_ready && legend_installed && storage_stop_draw && storage_input.connected &&
        menu_alpha && menus[6].id==6 && menus[6].draw==ui_base+0x195160 &&
        (uintptr_t)menus[6].update==ui_base+0x195710 &&
        *(const uint32_t *)(ui_base+0x1950cc)==0xe5901064 &&
        *(const uint32_t *)(ui_base+0x195730)==0xe5940064 &&
        *(const uint32_t *)(ui_base+0x1957b0)==0xe5940068 &&
        *(const uint32_t *)(ui_base+0x1957c8)==0xebfeea2a) {
        uintptr_t demo=so_symbol(module,"GAMEDEMO"), both=so_symbol(module,"_Z18Players_BothActivev");
        if (demo==ui_base+0x8118bc && both==ui_base+0x480200) {
            dialogs=(DialogDisplay){(void *)menus[3].draw,(void *)menus[6].draw,
                                    (const int *)demo,(int (*)(void))both};
            menus[3].draw=(uintptr_t)restart_dialog_draw;
            menus[6].draw=(uintptr_t)exit_dialog_draw;
        }
    }
    if (row_installed && ui_controller && open_menu && load_in_progress && menu_alpha &&
        menus && menus[1].id == 1 && menus[25].id == 25 &&
        menus[1].draw == ui_base + 0x192d00 &&
        (uintptr_t)menus[1].update == ui_base + 0x1923ac &&
        menus[25].draw == ui_base + 0x195dcc &&
        (uintptr_t)menus[25].update == ui_base + 0x195f8c) {
        original_main_update = menus[1].update;
        menus[1].update = console_main_update;
        install_title_legal(module);
        if (title_api.tag && storage_input.connected && hud_cutscene &&
            menus[0].id==0 && (uintptr_t)menus[0].update==ui_base+0x194618 &&
            *(const uint32_t *)(ui_base+0x1946b0)==0xebfee7dd &&
            *(const uint32_t *)(ui_base+0x1923d4)==0x05940068 &&
            *(const uint32_t *)(ui_base+0x1923f8)==0xeafef71e &&
            *(const uint32_t *)(ui_base+0x1924a8)==0x4a00004f &&
            *(const uint32_t *)(ui_base+0x192678)==0xe5940064) {
            TitleActions t={
                (void *)so_symbol(module,"GameMenu"),(void *)so_symbol(module,"GameMenuLevel"),
                (void *)so_symbol(module,"GameTimer"),(void *)so_symbol(module,"GAMEDEMO")
            };
            if (t.menus && t.level && t.timer && t.demo) title_actions=t;
        }
    }
}
