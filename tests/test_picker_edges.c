#include <assert.h>
#include "../source/picker_edges.h"

int main(void) {
    // The engine and Vita samples can be separated by one poll.
    assert(picker_cancel_input(0x2000,32,32,0));
    assert(picker_cancel_input(0,32,32,32));
    assert(picker_cancel_input(0x20,32,32,0x2020));
    assert(picker_cancel_input(0x2020,0x2020,0x2020,0x2020));
    assert(picker_cancel_input(0x2020,32,32,32));
    assert(!picker_cancel_input(0,32,32,0));
    assert(!picker_cancel_input(0x2000,32,0,32));
    assert(!picker_cancel_input(0x6000,32,32,32));
    assert(!picker_cancel_input(0x2000,96,96,96));
    assert(!picker_cancel_input(0,32,32,96));
    assert(!picker_cancel_input(0x2000,32,0x2020,32));
    assert(!picker_cancel_input(0x2000,0x2000,0x2000,32));
    assert(!picker_cancel_input(0x2000,32,32,0x60));
    return 0;
}
