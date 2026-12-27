#include <assert.h>
#include "play_clock.h"
int main(void) {
    uint32_t pos = 0;
    pos = play_elapsed(pos, 1000, 7000);
    assert(pos == 6000);
    pos = play_elapsed(pos, 20000, 23000); // resume at 20000
    assert(pos == 9000);
    pos = play_elapsed(pos, 30000, 30000);
    assert(pos == 9000);
    assert(play_elapsed(pos, UINT32_MAX - 100, 99) == 9200);
}
