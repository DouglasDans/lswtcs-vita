#include <assert.h>
#include "vita_mix.h"

int main(void) {
    assert(VITA_OUTPUT_BYTES == 1024);
    assert(mix_output(40000) == INT16_MAX);
    assert(mix_output(-40000) == INT16_MIN);
    for (int i = INT16_MIN; i <= INT16_MAX; i++)
        assert(mix_output(i) == i);

    MixFrame frame = {0};
    mix_add(&frame, 30000, -30000, 1, 1);
    mix_add(&frame, 10000, -10000, 1, 1);
    assert(mix_output(frame.left) == INT16_MAX && mix_output(frame.right) == INT16_MIN);
    mix_add(&frame, -20000, 20000, 0.5f, 0.5f);
    assert(mix_output(frame.left) == 30000 && mix_output(frame.right) == -30000);
    frame = (MixFrame){0};
    for (int i = 0; i < 32; ++i) mix_add(&frame, INT16_MAX, INT16_MIN, 1, 1);
    assert(frame.left == 32 * INT16_MAX && frame.right == 32 * INT16_MIN);
    assert(mix_output(frame.left) == INT16_MAX && mix_output(frame.right) == INT16_MIN);
    frame = (MixFrame){0};
    mix_add(&frame, 1200, 1200, 0, 0.25f);
    assert(!frame.left && frame.right == 300);
}
