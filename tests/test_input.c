// cc -std=c11 -Wall -Wextra -Werror tests/test_input.c -lm -o /tmp/test_input && /tmp/test_input
#include "../source/pad_input.h"
#include <assert.h>
#include <stdio.h>

int main(void) {
    PadAxis center = pad_axis(128, 126);
    assert(center.x == 0 && center.y == 0);
    PadAxis diagonal = pad_axis(211, 211);
    assert(diagonal.x > .999f && diagonal.y > .999f);
    PadAxis partial = pad_axis(170, 128);
    assert(partial.x > 0 && partial.x < 1 && partial.y == 0);
    for (int x = 0; x <= 255; ++x) {
        for (int y = 0; y <= 255; ++y) {
            PadAxis axis = pad_axis(x, y);
            assert(fabsf(axis.x) <= 1 && fabsf(axis.y) <= 1);
        }
    }

    puts("Input checks passed");
}
