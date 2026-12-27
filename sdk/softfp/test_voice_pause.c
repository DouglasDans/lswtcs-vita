#include <assert.h>
#include "voice.h"

int main(void) {
    for (unsigned channel=0; channel<32; ++channel) {
        VoiceEnd v={0};
        uint32_t t=UINT32_MAX-6000u+channel;
        voice_drained(&v,t);
        assert(!voice_notify(&v,t+5000,false,true,true));
        assert(!voice_notify(&v,t+60000,false,true,true));
        assert(v.pending);
        assert(voice_notify(&v,t+60001,true,false,true));
        assert(!voice_notify(&v,t+66000,true,false,true));

        voice_drained(&v,t);
        assert(!voice_notify(&v,t+4000,false,true,true));
        assert(!voice_notify(&v,t+9000,true,false,true));
        assert(voice_notify(&v,t+12000,true,false,true));

        voice_drained(&v,t);
        assert(!voice_notify(&v,t+30000,false,true,false));
        assert(!voice_notify(&v,t+31000,true,false,true));
        voice_drained(&v,t);
        assert(!voice_notify(&v,t+30000,false,false,true));
        assert(!voice_notify(&v,t+31000,true,false,true));
        voice_drained(&v,t);
        assert(!voice_notify(&v,t+30000,false,true,true));
        voice_cancel(&v);
        assert(!voice_notify(&v,t+31000,true,false,true));
    }
    return 0;
}
