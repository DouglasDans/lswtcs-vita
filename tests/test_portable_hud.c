#include <assert.h>
#include <math.h>
#include "../source/portable_layout.h"

int main(void) {
    assert(hud_total_site(0x1bc570 - 0x1bb6f0));
    assert(hud_total_site(0x1bcbb8 - 0x1bb6f0));
    assert(hud_total_site(0x1bd144 - 0x1bb6f0));
    assert(!hud_total_site(0x25e74c - 0x1bb6f0)); // results screen
    assert(!hud_total_site(0));
    assert(fabsf(480 * (1 + HUD_COIN_X) - 168) < 1);
    assert(fabsf(480 * (1 + HUD_TEXT_X) - 186) < 1);
    assert(480 * (HUD_TEXT_X - HUD_COIN_X) >= 17);
    assert(272 * HUD_ROW_DY >= 28);
    assert(272 * (1 - HUD_STATS_Y - HUD_ROW_DY) >= 40);
    assert(272 * (1 - HUD_STATS_Y) < 86);
    assert(hud_draw_stud(false, false));
    assert(!hud_draw_stud(true, true));
    assert(hud_draw_stud(true, false)); // second is the only available model
    assert(hud_draw_stud(false, true));
}
