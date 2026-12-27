#include <assert.h>
#include "vita_mix.h"
int main(void) {
    GainRamp r={0};
    mix_target(&r,1,0);
    MixFrame frame={0};
    mix_voice(&frame,32000,-32000,&r);
    assert(frame.left==32000 && !frame.right && !r.remaining);
    for (int i=1;i<=64;i++) {
        mix_target(&r,0,1);
        frame=(MixFrame){0};
        mix_voice(&frame,32000,-32000,&r);
        assert(frame.left==32000-i*500 && frame.right==-i*500);
    }
    assert(!r.remaining && r.left==0 && r.right==1);
    mix_target(&r,1,0);
    mix_voice(&frame,1,1,&r);
    mix_target(&r,0.5f,0.5f);
    assert(r.remaining==64);
    r.started=0;
    mix_target(&r,0,0);
    assert(!r.left && !r.right && !r.remaining);
}
