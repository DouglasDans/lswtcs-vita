#include <assert.h>
#include "../source/picker_pulse.h"

int main(void) {
    static const uintptr_t other_sites[] = {
        0, 0x21bfd4, 0x21bfdc, 0x1bc404, 0x4698d4, 0x4698f4,
        0x46c5fc, 0x48e254, 0x48e2f0, 0x48e378, 0x4f1364, 0x4f1514
    };
    for (unsigned i=0; i<sizeof other_sites/sizeof *other_sites; ++i)
        assert(!hide_picker_pulse(other_sites[i], false, true, 0, true, false));
    for (unsigned mask=0; mask<16; ++mask)
        for (int choice=-1; choice<=2; ++choice)
            assert(hide_picker_pulse(0x21bfd8, mask & 1, mask & 2, choice, mask & 4, mask & 8)
                == (mask == 6 && choice == 0));
    // The in-level portrait is distinct from the picker and autosave.
    for (unsigned mask=0; mask<16; ++mask)
        for (int menu=-1; menu<=35; ++menu)
            assert(hide_portrait_pulse(0x46c5fc, mask & 1, menu, mask & 2, mask & 4, mask & 8)
                == (mask == 2 && menu == -1));
    for (unsigned i=0; i<sizeof other_sites/sizeof *other_sites; ++i)
        assert(hide_portrait_pulse(other_sites[i], false, -1, true, false, false)
            == (other_sites[i] == 0x46c5fc));
    assert(!hide_portrait_pulse(0x21bfd8, false, -1, true, false, false));
    assert(!hide_portrait_pulse(0x46c5f8, false, -1, true, false, false));
    assert(!hide_portrait_pulse(0x46c600, false, -1, true, false, false));
    return 0;
}
