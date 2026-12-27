#pragma once

// Some callbacks process Accept first. Legal screens can even pop twice.
// Leave both the original focus and the game's own cancel policy intact.
static MenuUpdate original_cancel_update[36];
static uint32_t *shop_pad;
static const unsigned char *shop_packet;

static void cancel_update(LanguageMenu *menu, int id) {
    if (menu_cancel_conflict(menu,id)) menu->accepted=0;
    original_cancel_update[id](menu);
}

static void shop_cancel_update(LanguageMenu *menu) {
    // UpdateShop dispatches its handler before checking Cancel (0x2b404c).
    // Both the shelf and the code editor also read the raw edge (0x2b0704).
    if (!menu_cancel_conflict(menu,13) || !shop_packet[4] || shop_packet[5] ||
        shop_pad[2]!=0x60) {
        original_cancel_update[13](menu);
        return;
    }
    menu->accepted=0;
    shop_pad[2]=0x20;
    original_cancel_update[13](menu);
    if (shop_pad[2]==0x20) shop_pad[2]=0x60;
}

static void restart_cancel_update(LanguageMenu *m) { cancel_update(m,3); }
static void extras_cancel_update(LanguageMenu *m) { cancel_update(m,5); }
static void exit_cancel_update(LanguageMenu *m) { cancel_update(m,6); }
static void restore_cancel_update(LanguageMenu *m) { cancel_update(m,29); }
static void legal_options_cancel_update(LanguageMenu *m) { cancel_update(m,30); }
static void legal_screen_cancel_update(LanguageMenu *m) { cancel_update(m,31); }
static void controls_cancel_update(LanguageMenu *m) { cancel_update(m,35); }

static void install_menu_cancel(so_module *module, MenuEntry *menus) {
    if (!menus || !storage_input.connected || !hud_menu_id || !hud_cutscene) return;
    uintptr_t base=module->text_base;
    if ((uintptr_t)menus!=base+0x646e1c) return;
    // GameMenuInfo skips ID 28 in this release.
    static const struct {
        unsigned slot, id;
        uintptr_t update, check;
        uint32_t instruction;
        MenuUpdate wrapper;
    } handlers[]={
        { 3, 3,0x1950c4,0x1950cc,0xe5901064,restart_cancel_update},
        { 5, 5,0x191e38,0x191e44,0xe5900064,extras_cancel_update},
        { 6, 6,0x195710,0x195730,0xe5940064,exit_cancel_update},
        {13,13,0x195a7c,0x195af8,0xebfee9c1,shop_cancel_update},
        {28,29,0x1939e8,0x193a34,0xe5901064,restore_cancel_update},
        {29,30,0x192fbc,0x192ff4,0xe5940064,legal_options_cancel_update},
        {30,31,0x193460,0x1934a0,0xe5940064,legal_screen_cancel_update},
        {34,35,0x1942b4,0x1942c0,0xe5900064,controls_cancel_update}
    };
    for (size_t i=0;i<sizeof handlers/sizeof handlers[0];++i) {
        unsigned id=handlers[i].id;
        MenuEntry *entry=menus+handlers[i].slot;
        if (entry->id!=(int)id || (uintptr_t)entry->update!=base+handlers[i].update ||
            *(const uint32_t *)(base+handlers[i].check)!=handlers[i].instruction) continue;
        if (id==13) {
            uintptr_t pad=so_symbol(module,"GamePad"), packet=so_symbol(module,"MenuPacket");
            if (pad!=base+0x814814 || packet!=base+0x699534 ||
                *(const uint32_t *)(base+0x2b0704)!=0xe5932008 ||
                *(const uint32_t *)(base+0x2b404c)!=0xe12fff31 ||
                *(const uint32_t *)(base+0x2b4050)!=0xe5941068) continue;
            shop_pad=(uint32_t *)pad;
            shop_packet=(const unsigned char *)packet;
        }
        original_cancel_update[id]=entry->update;
        entry->update=handlers[i].wrapper;
    }
}
