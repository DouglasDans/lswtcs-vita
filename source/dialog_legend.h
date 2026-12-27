#pragma once
#include "context_prompts.h"

typedef struct {
    void (*restart)(LanguageMenu *);
    void (*exit)(LanguageMenu *);
    const int *demo;
    int (*both_active)(void);
} DialogDisplay;
static DialogDisplay dialogs;

// Keep the original question, progress warning and context-dependent choices.
// NewMenu measures entries by invoking draw with MenuStopDraw set.
static void dialog_legend(int id) {
    if (*storage_stop_draw || !*menu_alpha || !*hud_paused || *hud_cutscene ||
        hud_menu_id()!=id || *dialogs.demo || dialogs.both_active() ||
        !ui_controller() || !storage_local()) return;
    char line[112];
    if (action_labels(line,sizeof line,*hud_strings,726,727))
        legend_text(line,0.0f,-0.88f,1.0f,0.31f,0.31f,0.31f,0,255,224,125,*menu_alpha);
}

static void restart_dialog_draw(LanguageMenu *menu) {
    dialogs.restart(menu);
    dialog_legend(3);
}

static void exit_dialog_draw(LanguageMenu *menu) {
    dialogs.exit(menu);
    dialog_legend(6);
}
