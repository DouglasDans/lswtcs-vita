#pragma once
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <so_util/so_util.h>
#include "language_menu.h"
#include "console_display.h"
#include "portable_hud.h"
#include "console_menus.h"
#include "editor_controls.h"
#include "free_play.h"
#include "freeplay_hint_cancel.h"
#include "scene_profile.h"
#include "console_data.h"
#include "sound_profile.h"
#include "manual_jump.h"
#include "story_hints.h"
#include "button_render.h"
#include "shader_binding.h"
#include "pad_reader.h"
#include "hub_lookup.h"
#include "frame_phases.h"
#include "physical_start.h"

static int (*read_config_line)(unsigned char *);

static int console_config_line(unsigned char *parser) {
    for (;;) {
        int count = read_config_line(parser);
        if (count <= 0) return count;
        if (sound_profile(parser,count)) return count;
        if (scene_parser_line(parser, count)==SCENE_SKIP_LINE) continue;
        int adjusted = value_parser_line(parser, count);
        if (adjusted != -2) return adjusted;
    }
}

static void install_scene_profile(so_module *module) {
    uintptr_t address = so_symbol(module, "NuFParGetLine");
    uintptr_t *slot = hud_slot(module, address);
    if (!slot) return;
    read_config_line = (void *)address;
    *slot = (uintptr_t)console_config_line;
}

static void install_port_bindings(so_module *module) {
    install_language_input(module);
    uintptr_t base=module->text_base;
    uintptr_t device=so_symbol(module,"NuIOS_GetDeviceLanguage");
    uintptr_t *slot=hud_slot(module,device);
    uintptr_t list=so_symbol(module,"Text_LanguageList");
    if (slot && (uintptr_t)slot==base+0x640ab8 && device==base+0x1674e0 &&
        list==base+0x65906c && (uintptr_t)language_count==base+0x659070 &&
        (uintptr_t)original_language==base+0x195970 &&
        *(const uint32_t *)(base+0x231b84)==0xebfc85ce &&
        *(const uint32_t *)(base+0x231bb8)==0x0a0002cb &&
        *(const uint32_t *)(base+0x231ce4)==0xebfc7250) {
        language_list=(const LanguageEntry *const *)list;
        device_language=(int (*)(void))device;
        startup_language_site=base+0x231b88;
        *slot=(uintptr_t)console_device_language;
    }
    install_console_display(module);
    install_editor_controls(module);
    install_portable_hud(module);
    install_button_colors(module);
    install_shader_source(module);
    install_scene_profile(module);
    install_direct_hints(module);
    install_freeplay_hint_cancel(module);
    install_console_data(module);
    install_manual_jump(module);
    install_story_hints(module);
    install_pause_menu(module);
    install_free_play(module);
    install_physical_start(module);
    install_pad_reader(module);
    install_hub_lookup(module);
    install_frame_phases(module);
}
