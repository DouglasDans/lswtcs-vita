#pragma once
#include "reimpl/keycodes.h"
#include "utils/gamepad.h"

static inline unsigned pad_button(int android_code, int *is_success) {
    *is_success = 1;

    switch (android_code) {
        case AKEYCODE_BUTTON_START:
            return GAMEPAD_START;
        case AKEYCODE_DPAD_UP:
            return GAMEPAD_DUP;
        case AKEYCODE_DPAD_DOWN:
            return GAMEPAD_DDOWN;
        case AKEYCODE_DPAD_LEFT:
            return GAMEPAD_DLEFT;
        case AKEYCODE_DPAD_RIGHT:
            return GAMEPAD_DRIGHT;
        case AKEYCODE_BUTTON_SELECT:
            return GAMEPAD_SELECT;
        case AKEYCODE_BUTTON_A:
            return GAMEPAD_JUMP;
        case AKEYCODE_BUTTON_B:
            return GAMEPAD_SPECIAL;
        case AKEYCODE_BUTTON_X:
            return GAMEPAD_ACTION;
        case AKEYCODE_BUTTON_Y:
            return GAMEPAD_TAG;
        case AKEYCODE_BUTTON_L1:
            return GAMEPAD_L1;
        case AKEYCODE_BUTTON_R1:
            return GAMEPAD_R1;
        case AKEYCODE_BUTTON_L2:
            return GAMEPAD_L2;
        case AKEYCODE_BUTTON_R2:
            return GAMEPAD_R2;
        case AKEYCODE_BUTTON_THUMBL:
            return GAMEPAD_L3;
        case AKEYCODE_BUTTON_THUMBR:
            return GAMEPAD_R3;
        default:
            *is_success = 0;
            return 0;
    }
}
