#pragma once
#include "portable_layout.h"
#include <so_util/so_util.h>

// The loader and Android ARMv7 use base AAPCS. Keep the native formatter,
// object pointers, rotation, tint, opacity and score pulse.
typedef void (*TotalFn)(int, float, float, int, float, int, int, int);
typedef uintptr_t (*TextFn)(char *, float, float, float, float, float, float,
                            int, int, int, int, int);
typedef uintptr_t (*ModelFn)(float, float, float, float, float, float,
                             unsigned short, unsigned short, unsigned short, void *, int, float);
static TotalFn native_total;
static TextFn native_text;
static ModelFn native_model;
static uintptr_t panel_base;
static float *pickup_x;
typedef struct { bool active, drew_first; } PanelPass;
static _Thread_local PanelPass panel_pass;

static __attribute__((noinline)) void portable_total(int value, float y, float pulse, int save,
        float alpha, int red, int green, int blue) {
    uintptr_t caller = (uintptr_t)__builtin_return_address(0);
    PanelPass previous = panel_pass;
    bool active = save && hud_total_site(caller - panel_base);
    panel_pass = (PanelPass){active, false};
    native_total(value, y, pulse, save, alpha, red, green, blue);
    // The game normally writes two destinations, one on either side of the text.
    if (active) pickup_x[0] = pickup_x[1] = HUD_COIN_X;
    panel_pass = previous;
}

static __attribute__((noinline)) uintptr_t portable_text(char *text, float x, float y, float z,
        float sx, float sy, float sz, int flags, int r, int g, int b, int alpha) {
    uintptr_t site = (uintptr_t)__builtin_return_address(0) - (uintptr_t)native_total;
    if (site == 0xb8 && panel_pass.active) {
        x = HUD_TEXT_X;
        flags = (flags & ~8) | 2; // left align regardless of number of digits
        sx *= HUD_TEXT_SCALE;
        sy *= HUD_TEXT_SCALE;
        sz *= HUD_TEXT_SCALE;
    }
    return native_text(text, x, y, z, sx, sy, sz, flags, r, g, b, alpha);
}

static __attribute__((noinline)) uintptr_t portable_model(float x, float y, float z,
        float sx, float sy, float sz, unsigned short rx, unsigned short ry, unsigned short rz,
        void *object, int mode, float alpha) {
    uintptr_t site = (uintptr_t)__builtin_return_address(0) - (uintptr_t)native_total;
    if ((site == 0x198 || site == 0x234) && panel_pass.active) {
        if (!hud_draw_stud(site == 0x234, panel_pass.drew_first)) return 0;
        panel_pass.drew_first = true;
        x = HUD_COIN_X;
        sx *= HUD_COIN_SCALE;
        sy *= HUD_COIN_SCALE;
        sz *= HUD_COIN_SCALE;
    }
    return native_model(x, y, z, sx, sy, sz, rx, ry, rz, object, mode, alpha);
}

static uintptr_t *hud_slot(so_module *module, uintptr_t target) {
    if (!target) return NULL;
    for (int i = 0; i < module->num_relplt; ++i) {
        Elf32_Rel *rel = &module->relplt[i];
        if (ELF32_R_TYPE(rel->r_info) != R_ARM_JUMP_SLOT) continue;
        uintptr_t *slot = (uintptr_t *)(module->text_base + rel->r_offset);
        if (*slot == target) return slot;
    }
    return NULL;
}

#include "results_portrait.h"

static void install_portable_hud(so_module *module) {
    install_results_portrait(module);
    panel_base = so_symbol(module, "_Z9DrawPanelv");
    native_total = (TotalFn)so_symbol(module, "_Z14CoinTotal_Drawiffifiii");
    native_text = (TextFn)so_symbol(module, "Text3DEx");
    native_model = (ModelFn)so_symbol(module, "_Z17DrawPanel3DObjectfffffftttP12nuhspecial_sif");
    pickup_x = (float *)so_symbol(module, "cointotal_x");
    float *stats = (float *)so_symbol(module, "STATSPOSY");
    float *dy = (float *)so_symbol(module, "COINTOTAL_SCOREDY");
    uintptr_t *total = hud_slot(module, (uintptr_t)native_total);
    uintptr_t *text = hud_slot(module, (uintptr_t)native_text);
    uintptr_t *model = hud_slot(module, (uintptr_t)native_model);
    if (!panel_base || !total || !text || !model || !pickup_x || !stats || !dy) return;
    if (*stats != 0.745f || *dy != -0.005f) return;
    *stats = HUD_STATS_Y;
    *dy = HUD_ROW_DY;
    *text = (uintptr_t)portable_text;
    *model = (uintptr_t)portable_model;
    *total = (uintptr_t)portable_total;
}
