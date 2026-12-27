#pragma once
// The mobile path graph also carries blockers for movable platforms. Leave
// those intact and disable only the gesture controller's own jump assists.
typedef void (*GestureJump)(void *, void *);
static GestureJump jump_gap_native, jump_stuck_native;
static int (*jump_controller)(void);

static void jump_gap(void *controller, void *player) {
    if (!jump_controller()) jump_gap_native(controller,player);
}

static void jump_stuck(void *controller, void *player) {
    if (!jump_controller()) jump_stuck_native(controller,player);
}

static void install_manual_jump(so_module *module) {
    uintptr_t gap = so_symbol(module,
        "_ZN36MechInputTouchGestureBasedController22ProcessAutoJumpOverGapEP12GameObject_s");
    uintptr_t stuck = so_symbol(module,
        "_ZN36MechInputTouchGestureBasedController24ProcessAutoJumpWhenStuckER12GameObject_s");
    uintptr_t detect = so_symbol(module, "Controller_IsConnected");
    if (gap != module->text_base + 0x463604 || stuck != module->text_base + 0x463964 ||
        detect != module->text_base + 0x166948) return;
    uintptr_t *a = hud_slot(module,gap), *b = hud_slot(module,stuck);
    if (!a || !b) return;
    jump_controller = (int (*)(void))detect;
    jump_gap_native = (GestureJump)gap;
    jump_stuck_native = (GestureJump)stuck;
    *a = (uintptr_t)jump_gap;
    *b = (uintptr_t)jump_stuck;
}
