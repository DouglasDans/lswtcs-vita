#pragma once

// Loading and credits register an Android gesture which writes GAMEPAD_START
// and SkipTextScroll. Both screens already read the physical pad separately.
static void ignore_start_gesture(void *system) {
    (void)system;
}

static bool install_physical_start(so_module *module) {
    uintptr_t base=module->text_base;
    if (!base) return false;
    uintptr_t add=so_symbol(module,"_ZN11MechSystems23HookUpClickToPressStartEv");
    uintptr_t remove=so_symbol(module,"_ZN11MechSystems23UnhookClickToPressStartEv");
    uintptr_t *a=hud_slot(module,add), *b=hud_slot(module,remove);
    if (add!=base+0x473b3c || remove!=base+0x473b50 ||
        (uintptr_t)a!=base+0x63ff50 || (uintptr_t)b!=base+0x63ff94 ||
        *(uint32_t *)(base+0x1a35f0)!=0xebfeb6a5 || *(uint32_t *)(base+0x1a4780)!=0xebfeb274 ||
        *(uint32_t *)(base+0x4e8ec0)!=0xeaf1a071 || *(uint32_t *)(base+0x4e9438)!=0xebf19f46 ||
        *(uint32_t *)(base+0x1a42ec)!=0xe110000c || *(uint32_t *)(base+0x4e9420)!=0xe1110002)
        return false;
    *a=*b=(uintptr_t)ignore_start_gesture;
    return true;
}
