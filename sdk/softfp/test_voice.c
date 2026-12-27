#include <assert.h>
#include "voice.h"

int main(void) {
    VoiceEnd v = {0};
    assert(!voice_due(&v, 13000, true));
    for (unsigned i = 0; i < 100; ++i) {
        uint32_t now = i * 40000;
        voice_drained(&v, now);
        assert(!voice_due(&v, now + 11999, true));
        assert(voice_due(&v, now + 12000, true));
        assert(!voice_due(&v, now + 18000, true));
    }
    voice_drained(&v, 300);
    voice_cancel(&v);
    assert(!voice_due(&v, 20000, true));
    voice_drained(&v, 300);
    assert(!voice_due(&v, 20000, false));
    assert(!voice_due(&v, 21000, true));
    voice_drained(&v, UINT32_MAX - 5000);
    assert(voice_due(&v, 7000, true));
}
