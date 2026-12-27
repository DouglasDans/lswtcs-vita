#include <assert.h>
#include "../source/pad_buttons.h"

int main(void) {
    const int keys[] = {AKEYCODE_DPAD_UP, AKEYCODE_DPAD_DOWN, AKEYCODE_DPAD_LEFT,
        AKEYCODE_DPAD_RIGHT, AKEYCODE_BUTTON_A, AKEYCODE_BUTTON_Y,
        AKEYCODE_BUTTON_START, AKEYCODE_BUTTON_SELECT, AKEYCODE_BUTTON_L1};
    const unsigned expected[] = {GAMEPAD_DUP, GAMEPAD_DDOWN, GAMEPAD_DLEFT,
        GAMEPAD_DRIGHT, GAMEPAD_MENUSELECT, GAMEPAD_MENUCANCEL,
        GAMEPAD_START, GAMEPAD_SELECT, GAMEPAD_L1};
    unsigned held = 0;
    int success;
    for (unsigned i = 0; i < sizeof(keys)/sizeof(*keys); ++i) {
        unsigned bit = pad_button(keys[i], &success);
        assert(success && bit == expected[i] && bit && !(bit & held));
        held |= bit;
    }
    assert(!pad_button(AKEYCODE_HOME, &success) && !success);
    assert(!pad_button(-1, &success) && !success);
}
