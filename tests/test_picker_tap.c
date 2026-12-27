#include <assert.h>
#include "../source/pad_tap.h"

int main(void) {
    PadTaps t={0};
    unsigned x=GAMEPAD_JUMP, back=GAMEPAD_SPECIAL;
    assert(!picker_tap_sample(&t,0,x,1,0,1000));
    assert(picker_tap_sample(&t,0,x,1,0,34000)==x);
    assert(!picker_tap_sample(&t,0,0,1,0,67000));
    assert(!picker_tap_sample(&t,0,back,2,1,80000));
    assert(!picker_tap_sample(&t,0,x,2,1,90000));
    assert(picker_tap_sample(&t,0,back,2,1,100000)==back);
    assert(!picker_tap_sample(&t,0,back,2,1,120000));
    assert(!picker_tap_sample(&t,0,x|back,2,1,150000));
    assert(!picker_tap_sample(&t,0,back,2,1,360000));
    assert(picker_tap_sample(&t,GAMEPAD_DUP,back,2,1,370000)==GAMEPAD_DUP);
    assert(!picker_tap_sample(&t,0,back,2,1,380000));
    assert(!picker_tap_sample(&t,0,back,0,0,390000));
    assert(!picker_tap_sample(&t,0,back,1,0,400000));
    assert(picker_tap_sample(&t,back,back,1,0,410000)==back);
    assert(!picker_tap_sample(&t,0,back,1,0,420000));
}
