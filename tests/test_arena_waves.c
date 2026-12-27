#include <assert.h>
#include <string.h>
#include "../source/arena_waves.h"

int main(void) {
    static unsigned char sample[ARENA_LENGTH];
    sample[0xbec]=4;
    sample[0xd58]=5;
    sample[0xfe4]=4;
    sample[0x1ba4]=4;
    sample[0x1d98]=4;
    sample[0x1e20]=4;
    unsigned char before[ARENA_LENGTH];
    memcpy(before,sample,sizeof before);
    assert(!arena_adjust(NULL,sizeof sample));
    assert(!arena_adjust(sample,sizeof sample-1));
    assert(!arena_adjust(sample,sizeof sample));
    assert(!memcmp(before,sample,sizeof sample));
    assert(!arena_image(sample,sizeof sample));
}
