#pragma once
#include "context_prompts.h"

typedef struct {
    MenuUpdate mode,bonus,episode;
    uint32_t *pad;
    const unsigned char *packet;
    const int *mode_phase;
    const unsigned char *bonus_phase,*episode_phase;
    const int *focus;
    const unsigned char *finished;
    const int *demo;
    int (*both_active)(void);
    const int8_t *episode_index;
    const int *episode_count;
    const unsigned char *const *episodes, *const *area_save;
} ChapterUI;
static ChapterUI chapters;

static bool solo_chapter(void) {
    return chapters.packet[4] && !chapters.packet[5] && !*hud_paused && !*hud_cutscene &&
           !*chapters.demo && !chapters.both_active() && storage_local();
}

// All three handlers inspect GamePad+8 before the menu's touch snapshot.
// During a simultaneous physical press, pass the original Back edge only.
static void chapter_update(LanguageMenu *menu, MenuUpdate update, int id, bool selecting) {
    uint32_t *edge=chapters.pad+2;
    if (!selecting || !menu || *edge!=0x60 || ((const unsigned char *)menu)[0xf5] ||
        !menu_cancel_conflict(menu,id) || !solo_chapter()) {
        update(menu);
        return;
    }
    menu->accepted=0;
    *edge=0x20;
    update(menu);
    if (*edge==0x20) *edge=0x60;
}

static void mode_update(LanguageMenu *menu) {
    chapter_update(menu,chapters.mode,15,!*chapters.mode_phase);
}
static void bonus_update(LanguageMenu *menu) {
    chapter_update(menu,chapters.bonus,16,!*chapters.bonus_phase && !*bonus_display.arcade);
}
static void episode_update(LanguageMenu *menu) {
    chapter_update(menu,chapters.episode,18,!*chapters.episode_phase);
}

// The Free Play and Challenge rows both reject an unfinished area at
// 0x22ac24 and 0x22ac58. Leave all other availability decisions to the game.
static bool chapter_unfinished(void) {
    if (!chapters.mode || *chapters.mode_phase || !solo_chapter() ||
        (*chapters.focus!=1 && *chapters.focus!=2)) return false;
    int level=*bonus_display.level;
    if (level<0 || level>=*bonus_display.level_count || level>INT32_MAX/324 ||
        !*bonus_display.levels) return false;
    int area=(int8_t)(*bonus_display.levels)[(size_t)level*324+175];
    return area>=0 && area<*bonus_display.area_count && !chapters.finished[area*12];
}

// Only the initial episode list uses the area check at 0x228dd8..0x228e00.
// Other phases, including clip selection, keep their native prompt.
static bool episode_closed(void) {
    if (!chapters.episode || *chapters.episode_phase || !solo_chapter() ||
        !*chapters.episodes || !*chapters.area_save) return false;
    int index=*chapters.episode_index;
    if (index<0 || index>=*chapters.episode_count) return false;
    int16_t area;
    memcpy(&area,*chapters.episodes+28*index+4,sizeof area);
    return area>=0 && area<*bonus_display.area_count && !(*chapters.area_save)[area*12];
}
