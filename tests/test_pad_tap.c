#include <assert.h>
#include "../source/pad_tap.h"

static PadTaps t;
static unsigned read_pad(unsigned raw,uintptr_t actor,uint32_t now) {
    return pad_tap_sample(&t,raw,atomic_exchange(&t.edges,0),actor,now);
}
int main(void) {
    const unsigned x=GAMEPAD_JUMP, circle=GAMEPAD_SPECIAL;
    for (unsigned bit=1;bit<=GAMEPAD_DLEFT;bit<<=1) {
        read_pad(0,1,0);
        pad_tap_press(&t,bit);
        assert(read_pad(0,1,194000)==(bit&TAP_ACTIONS));
        assert(!read_pad(0,1,210000));
        pad_tap_press(&t,bit);
        assert(read_pad(bit,1,220000)==bit);
        assert(read_pad(bit,1,230000)==bit);
        assert(!read_pad(0,1,240000));
    }
    pad_tap_press(&t,x);pad_tap_press(&t,circle);
    assert(!read_pad(0,1,250000));
    pad_tap_press(&t,x);
    assert(read_pad(GAMEPAD_START,1,260000)==GAMEPAD_START);
    read_pad(0,1,270000);
    pad_tap_press(&t,x);
    assert(!read_pad(0,2,280000));
    pad_tap_press(&t,x);
    assert(!read_pad(0,0,290000));
    pad_tap_press(&t,x);
    assert(!read_pad(0,1,300000));
    pad_tap_press(&t,x);
    assert(!read_pad(0,1,500001));
    read_pad(0,1,UINT32_MAX-4000);
    pad_tap_press(&t,x);
    assert(read_pad(GAMEPAD_DUP,1,12000)==(GAMEPAD_DUP|x));
    pad_tap_press(&t,x);
    assert(!read_pad(0,1,23000));
    return 0;
}
