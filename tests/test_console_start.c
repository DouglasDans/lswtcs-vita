#include <assert.h>
#include "../source/console_start.h"

int main(void) {
    short touch = 5, start = 9, other = 3;
    uintptr_t slot = (uintptr_t)&touch;
    assert(!console_start_slot(&slot, false, (uintptr_t)&touch, (uintptr_t)&start));
    assert(!console_start_slot(&slot, true, (uintptr_t)&other, (uintptr_t)&start));
    assert(!console_start_slot(&slot, true, (uintptr_t)&touch, 0));
    assert(slot == (uintptr_t)&touch);
    assert(console_start_slot(&slot, true, (uintptr_t)&touch, (uintptr_t)&start));
    assert(*(short *)slot == 9 && touch == 5);
    start = 12;
    assert(*(short *)slot == 12);
    assert(!console_start_slot(&slot, true, (uintptr_t)&touch, (uintptr_t)&start));
}
