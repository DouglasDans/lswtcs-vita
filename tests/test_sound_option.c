#include <assert.h>
#include "../source/sound_option.h"
int main(void) {
    int level=10;
    assert(sound_step(level,0,1)==10);
    assert(sound_step(level,1,1)==10);
    for(int i=0;i<20;i++)level=sound_step(level,0x8000,0);
    assert(level==0 && sound_gain(0.8f,level)==0);
    for(int i=0;i<5;i++)level=sound_step(level,0,0x2000);
    assert(level==5 && sound_gain(0.8f,level)==0.4f);
    assert(sound_gain(0.2f,level)==0.1f);
    assert(sound_gain(0.8f,10)==0.8f);
    assert(sound_step(3,0,0)==3);
}
