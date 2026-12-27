#pragma once
#include "context_prompts.h"

typedef struct {
    MenuUpdate update;
    uint32_t *pad;
    const unsigned char *packet;
    const unsigned char *const *system;
    const int *focus, *left, *right, *demo;
    int (*both_active)(void);
} MissionUI;
static MissionUI mission_ui;

static int solo_mission_count(void) {
    const MissionUI *ui=&mission_ui;
    if (!ui->update || !*ui->system || !ui->packet[4] || ui->packet[5] ||
        ui->packet[8] || ui->packet[9] || *hud_paused || *hud_cutscene || *ui->demo ||
        !storage_local() || ui->both_active()) return 0;
    int count=(*ui->system)[0x1c];
    return (unsigned)*ui->focus < (unsigned)count ? count : 0;
}

static void mission_update(LanguageMenu *menu) {
    // MenuUpdateMissions reads GamePad+8 at 0x175968, testing Select before
    // Exit. Only disambiguate a simultaneous physical edge in solo mode.
    uint32_t *edge=mission_ui.pad+2;
    if (!menu || *edge!=0x60 || ((const unsigned char *)menu)[0xf5] ||
        !menu_cancel_conflict(menu,8) || !solo_mission_count()) {
        mission_ui.update(menu);
        return;
    }
    menu->accepted=0;
    *edge=0x20;
    mission_ui.update(menu);
    if (*edge==0x20) *edge=0x60;
}

// Shoulders stop at the first and last targets (0x175d40..0x175d84).
static bool mission_labels(char *out, size_t size, char **table) {
    int count=solo_mission_count();
    if (count<2 || *mission_ui.left!=5 || *mission_ui.right!=10 ||
        !table || !table[832] || !*table[832]) return false;
    int focus=*mission_ui.focus;
    char actions[112];
    if (!action_labels(actions,sizeof actions,table,726,709)) return false;
    int n=snprintf(out,size,"%s%s%s  %s      %s",focus ? shoulder_label(true) : "",
                   focus && focus+1<count ? " " : "",focus+1<count ? shoulder_label(false) : "",
                   table[832],actions);
    return n>0 && (size_t)n<size;
}
