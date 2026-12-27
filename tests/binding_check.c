#include "../source/config.h"
#ifndef DATA_PATH
#define DATA_PATH "ux0:data/lswtcs/"
#endif
// ARM integration check for the supported Android image. Never call Android
// functions. The image is ordinary data, with only internal references linked.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../source/port_bindings.h"
#include "../source/arena_waves.h"
#include "../source/object_targets.h"
#include "../source/portrait_scan.h"
#include "../source/area_score.h"
#include "../source/episode_one.h"

uint32_t phase_begin(void) { return 0; }
void phase_end(uint32_t start,unsigned phase) { (void)start; (void)phase; }
int _newlib_heap_size_user = 32 * 1024 * 1024;

// Same defined-symbol fallback as the loader, without its hash accelerator.
uintptr_t so_symbol(so_module *m, const char *name) {
    for (int i=0; i<m->num_dynsym; ++i) {
        Elf32_Sym s=m->dynsym[i];
        if (s.st_shndx && s.st_info && !strcmp(name,m->dynstr+s.st_name))
            return m->text_base+s.st_value;
    }
    return 0;
}

static void link_data(so_module *m, Elf32_Rel *entries, int count) {
    for (int i=0; i<count; ++i) {
        Elf32_Rel r=entries[i];
        Elf32_Sym s=m->dynsym[ELF32_R_SYM(r.r_info)];
        uintptr_t *p=(void *)(m->text_base+r.r_offset);
        switch (ELF32_R_TYPE(r.r_info)) {
        case R_ARM_RELATIVE: *p+=m->text_base; break;
        case R_ARM_ABS32: if (s.st_shndx) *p+=m->text_base+s.st_value; break;
        case R_ARM_GLOB_DAT:
        case R_ARM_JUMP_SLOT: if (s.st_shndx) *p=m->text_base+s.st_value; break;
        }
    }
}

#define CHECK(x) do { if (!(x)) { fprintf(log,"FAIL %s\n",#x); ++failed; } } while (0)
#define SLOT(fn) CHECK(hud_slot(&m,(uintptr_t)(fn))!=NULL)

#include "binding_callbacks.h"

int binding_check(FILE *log) {
    // The host checks the exact input digest before copying it to the profile.
    unsigned failed=0;
    unsigned char *mem=calloc(1,6502032+14337608);
    FILE *f=fopen("ux0:data/bindings.bin","rb");
    if (!f || !mem || fread(mem,1,6495758,f)!=6495758 ||
        fseek(f,6497936,SEEK_SET) || fread(mem+6502032,1,410468,f)!=410468) return 1;
    fclose(f);
    // The arena lies entirely inside the first, unrelocated segment.
    mem[0x29a3dc]^=1;
    CHECK(!object_target_image(mem,ARENA_IMAGE_BYTES) && mem[0x272fa6]==0x81);
    mem[0x29a3dc]^=1;
    CHECK(object_target_image(mem,ARENA_IMAGE_BYTES));
    CHECK(mem[0x29a3de]==0xc1 && mem[0x2967a2]==0xc1 && mem[0x29a2f2]==0xc1);
    CHECK(mem[0x2876ee]==0x81 && mem[0x287716]==0x81);
    CHECK(!portrait_image(mem,ARENA_IMAGE_BYTES-1));
    mem[0x3f6184]^=1;
    CHECK(!portrait_image(mem,ARENA_IMAGE_BYTES));
    mem[0x3f6184]^=1;
    CHECK(portrait_image(mem,ARENA_IMAGE_BYTES));
    CHECK(!portrait_image(mem,ARENA_IMAGE_BYTES));
    CHECK(!memcmp(mem+PORTRAIT_SITE,portrait_gate,sizeof portrait_gate));
    CHECK(!trial_image(mem,ARENA_IMAGE_BYTES-1));
    mem[TRIAL_SITE]^=1;
    CHECK(!trial_image(mem,ARENA_IMAGE_BYTES));
    mem[TRIAL_SITE]^=1;
    CHECK(trial_image(mem,ARENA_IMAGE_BYTES));
    CHECK(!trial_image(mem,ARENA_IMAGE_BYTES));
    CHECK(!area_score_image(mem,ARENA_IMAGE_BYTES-1));
    CHECK(pack_word(mem+SCORE_STORE)==0x05810000);
    mem[SCORE_START]^=1;
    CHECK(!area_score_image(mem,ARENA_IMAGE_BYTES));
    mem[SCORE_START]^=1;
    CHECK(pack_word(mem+SCORE_STORE)==0x05810000);
    CHECK(area_score_image(mem,ARENA_IMAGE_BYTES));
    CHECK(pack_word(mem+SCORE_STORE)==0xe320f000);
    CHECK(!area_score_image(mem,ARENA_IMAGE_BYTES));
    CHECK(!episode_one_image(mem,ARENA_IMAGE_BYTES-1));
    mem[0x276bc8]^=1;
    CHECK(!episode_one_image(mem,ARENA_IMAGE_BYTES));
    CHECK(pack_word(mem+0x272c20)==0xe5960000);
    mem[0x276bc8]^=1;
    mem[0x272bc4]^=1;
    CHECK(!episode_one_image(mem,ARENA_IMAGE_BYTES));
    CHECK(pack_word(mem+0x276bc8)==0xe5911000);
    mem[0x272bc4]^=1;
    CHECK(episode_one_image(mem,ARENA_IMAGE_BYTES));
    CHECK(!episode_one_image(mem,ARENA_IMAGE_BYTES));
    CHECK(pack_word(mem+0x272c20)==0xe3a00000 && pack_word(mem+0x272c70)==0xe3a00000);
    CHECK(pack_word(mem+0x272d80)==0xe3a01000 && pack_word(mem+0x276bc8)==0xe3a01000);
    unsigned char *arena=mem+ARENA_START;
    CHECK(!arena_image(mem,ARENA_IMAGE_BYTES-1));
    CHECK(arena_signature(arena)==0xe940c2d9u);
    arena[0x1e20]^=1;
    CHECK(!arena_image(mem,ARENA_IMAGE_BYTES));
    arena[0x1e20]^=1;
    CHECK(arena_image(mem,ARENA_IMAGE_BYTES));
    CHECK(!arena_image(mem,ARENA_IMAGE_BYTES));
    CHECK(arena_signature(arena)==0xa0b6b5bdu);
    so_module m={
        .text_base=(uintptr_t)mem, .dynstr=(char *)mem+289648,
        .dynsym=(void *)(mem+496), .num_dynsym=289152/sizeof(Elf32_Sym),
        .reldyn=(void *)(mem+1169408), .num_reldyn=141760/sizeof(Elf32_Rel),
        .relplt=(void *)(mem+1311168), .num_relplt=57424/sizeof(Elf32_Rel),
    };
    link_data(&m,m.reldyn,m.num_reldyn);
    link_data(&m,m.relplt,m.num_relplt);
    CHECK(arena_signature(arena)==0xa0b6b5bdu);
    uintptr_t add=*(uintptr_t *)(mem+0x63ff50);
    *(uint32_t *)(mem+0x4e9420)^=1;
    CHECK(!install_physical_start(&m));
    CHECK(*(uintptr_t *)(mem+0x63ff50)==add);
    CHECK(*(uintptr_t *)(mem+0x63ff94)==m.text_base+0x473b50);
    *(uint32_t *)(mem+0x4e9420)^=1;
    install_port_bindings(&m);
    CHECK(*(uintptr_t *)(mem+0x63ff50)==(uintptr_t)ignore_start_gesture);
    CHECK(*(uintptr_t *)(mem+0x63ff94)==(uintptr_t)ignore_start_gesture);
    CHECK(update_objects_native && update_level_native && stream_level_native);
    CHECK(prepare_objects_native && draw_objects_native && draw_scene_native);
    CHECK(*(uintptr_t *)(mem+0x63f58c)==(uintptr_t)phase_scene);
    MenuEntry *menus=(void *)so_symbol(&m,"GameMenuInfo");
    CHECK(menus && menus[1].update==console_main_update);
    CHECK(menus && menus[2].draw==(uintptr_t)pause_draw && menus[2].update==pause_update);
    CHECK(menus && menus[7].update==update_language);
    CHECK(menus && menus[12].update==editor_update);
    CHECK(editor_text && editor_connected);
    CHECK(menus && menus[25].update==options_update);
    CHECK(menus && menus[26].draw==(uintptr_t)manual_draw && menus[26].update==manual_update);
    CHECK(manual_catalog.count[0]==36);
    CHECK(pause_open_hints && manual_column);
    CHECK(menus && menus[27].draw==(uintptr_t)cut_pause_draw && menus[27].update==cut_pause_update);
    CHECK(draw_prompt==cut_pause_prompt);
    CHECK(title_api.tag && confirm_back_ready);
    CHECK(picker_cancel.pad && (uintptr_t)choice_animation==m.text_base+0x6bb76c);
    CHECK(portrait_paused && portrait_paused==hud_paused);
    CHECK(packed_script_caller==m.text_base+0x3a2608);
    CHECK(!pack_word(mem+0x6687bc));
    for (unsigned i=0;i<54;++i) CHECK(mem[0x652b84+i*36+4]&8);
    CHECK(!pack_word(mem+0x652b84+35*36+24) && !pack_word(mem+0x652b84+36*36+24));
    CHECK(storage_input.connected && storage_input.used);
    CHECK(bonus_display.arcade && bonus_display.level && bonus_display.areas);
    CHECK(menus && menus[8].update==mission_update && mission_ui.focus==(const int *)(m.text_base+0x699210));
    CHECK(menus && menus[15].update==mode_update && menus[16].update==bonus_update && menus[18].update==episode_update);
    CHECK(kit_display.wait && kit_display.current==(const int *)(m.text_base+0x6bb72c));
    CHECK(menus && menus[3].draw==(uintptr_t)restart_dialog_draw && menus[6].draw==(uintptr_t)exit_dialog_draw);
    for (unsigned i=0;i<18;++i) {
        CHECK(!!original_storage[i]==(i==0 || i==5 || i==8 || i==12 || i==13 || i==16 || i==17));
        CHECK(!!original_storage_update[i]==!!original_storage[i]);
    }
    CHECK(hoth_ready);
    SLOT(console_areas); CHECK(title_actions.level && title_actions.timer);
    SLOT(console_device_language); CHECK(language_list && startup_language_site==m.text_base+0x231b88);
    CHECK(cut_choice.viewer_active && cut_choice.level && cut_choice.gameplay);
    SLOT(hub_update_characters); SLOT(hub_collect_index);
    SLOT(read_physical_buttons); CHECK(pad_reader.read && pad_reader.player);
    CHECK(bridge_terrain_site==m.text_base+0x311b50);
    SLOT(level_buffer); SLOT(picker_collection_got); CHECK(picker_input_verified);
    SLOT(freeplay_character); SLOT(freeplay_clear); SLOT(freeplay_load);
    SLOT(results_icon); SLOT(shader_source_size);
    CHECK(menus && menus[5].draw==(uintptr_t)extras_draw && menus[5].update==extras_cancel_update);
    CHECK(shop_pad && shop_packet);
    static const unsigned cancel_ids[]={3,5,6,13,29,30,31,35};
    for (unsigned i=0;i<sizeof cancel_ids/sizeof cancel_ids[0];++i)
        CHECK(original_cancel_update[cancel_ids[i]]);
    SLOT(hoth_spawn); SLOT(hoth_state);
    CHECK(pack_word(mem+0x652b84+35*36+20)==(uintptr_t)automatic_portrait_hint);
    CHECK(pack_word(mem+0x652b84+36*36+20)==(uintptr_t)automatic_portrait_hint);
    SLOT(console_row); SLOT(console_prompt); SLOT(console_load_text);
    SLOT(console_ring); SLOT(console_legend); SLOT(portable_text);
    SLOT(portable_total); SLOT(portable_model); SLOT(console_config_line);
    SLOT(button_print); SLOT(encode_buttons);
    CHECK(deferred_shoulders);
    CHECK(music_locked && option_left && option_right);
    SLOT(scene_file); SLOT(scene_open); SLOT(load_path_pack); SLOT(console_item_info); SLOT(jump_gap); SLOT(jump_stuck);
    SLOT(story_open); SLOT(story_create); SLOT(console_sound); SLOT(options_entry);
    SLOT(update_picker); SLOT(draw_picker); SLOT(console_radar_pulse);
    if (!failed) failed+=verify_menu_callbacks(log,menus);
    free(mem);
    return failed!=0;
}
