#pragma once
#include <stdint.h>
#include <string.h>

typedef void (*ResultIconFn)(int, float, float, float, float, int, float, float, int, void *);
typedef struct {
    const int *green, *blue, *demo, *arcade, *client, *host;
    int (*both_active)(void);
} ResultPortrait;
static ResultPortrait result_portrait;
static ResultIconFn native_icon;

// DrawStatusScreen hardcodes green for the first portrait. DrawPanel and
// the Free Play picker use blue. Leave every other DrawCharIcon site alone.
static int result_frame(uintptr_t site, int character, int frame) {
    if (site != 0x1754ec || frame != 165 || character < 0) return frame;
    const ResultPortrait *p = &result_portrait;
    if (!results_packet[0xb2] || !results_packet[0xa4] || results_packet[0xa5] ||
        *hud_paused || *hud_cutscene || *p->demo || *p->arcade || *p->client || *p->host ||
        *p->green != 165 || *p->blue != 166) return frame;
    int16_t first;
    memcpy(&first, results_packet + 0x9c, sizeof first);
    if (first != character || hud_menu_id() != 1024 || !results_connected() || p->both_active())
        return frame;
    return 166;
}

static __attribute__((noinline)) void results_icon(int character, float x, float y, float z,
        float size, int frame, float alpha, float opacity, int flag, void *special) {
    uintptr_t site = (uintptr_t)__builtin_return_address(0) - ui_base;
    if (!special && flag == 1) frame = result_frame(site, character, frame);
    native_icon(character, x, y, z, size, frame, alpha, opacity, flag, special);
}

static void install_results_portrait(so_module *module) {
    if (!ui_base || ui_base != module->text_base || !results_packet || !results_connected ||
        !hud_paused || !hud_cutscene || !hud_menu_id) return;
    uintptr_t icon = so_symbol(module, "_Z12DrawCharIconiffffiffiP12nuhspecial_s");
    uintptr_t *slot = hud_slot(module, icon);
    if (icon != ui_base + 0x475f38 || (uintptr_t)slot != ui_base + 0x63f258 ||
        *(const uint32_t *)(ui_base + 0x1754cc) != 0xe3a070a5 ||
        *(const uint32_t *)(ui_base + 0x1754e8) != 0xebff652d ||
        *(const uint32_t *)(ui_base + 0x1bd238) != 0xe3a000a6 ||
        *(const uint32_t *)(ui_base + 0x21c0d4) != 0xe3a000a6) return;
    ResultPortrait p = {
        (const int *)so_symbol(module, "LEGOOBJ_ICON_FRAME_GREEN"),
        (const int *)so_symbol(module, "LEGOOBJ_ICON_FRAME_BLUE"),
        (const int *)so_symbol(module, "GAMEDEMO"), (const int *)so_symbol(module, "Arcade"),
        (const int *)so_symbol(module, "netclient"), (const int *)so_symbol(module, "nethost"),
        (int (*)(void))so_symbol(module, "_Z18Players_BothActivev")
    };
    if ((uintptr_t)p.green != ui_base + 0x658890 || (uintptr_t)p.blue != ui_base + 0x658894 ||
        (uintptr_t)p.demo != ui_base + 0x8118bc || (uintptr_t)p.arcade != ui_base + 0x8118a0 ||
        (uintptr_t)p.client != ui_base + 0x83d348 || (uintptr_t)p.host != ui_base + 0x83d34c ||
        (uintptr_t)p.both_active != ui_base + 0x480200) return;
    result_portrait = p;
    native_icon = (ResultIconFn)icon;
    *slot = (uintptr_t)results_icon;
}
