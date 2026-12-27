#include <assert.h>
#include "pcm.h"
int main(void) {
    int16_t stereo[480*2] = {INT16_MIN, INT16_MAX, INT16_MAX, INT16_MIN};
    int16_t *data = NULL;
    uint32_t bytes = 0;
    assert(convert_pcm(stereo, sizeof stereo, 48000000, 44100, 16, 2, &data, &bytes) == 0);
    assert(bytes == 441 * 4 && data[0] == INT16_MIN && data[1] == INT16_MAX);
    free(data);
    int16_t mono[320] = {INT16_MIN, INT16_MAX};
    assert(convert_pcm(mono, sizeof mono, 32000000, 44100, 16, 1, &data, &bytes) == 0);
    assert(bytes == 441 * 4 && data[2] > 14000 && data[2] == data[3]);
    free(data);
    unsigned char raw[2] = {0, 255};
    assert(convert_pcm(raw, sizeof raw, 22050000, 44100, 8, 1, &data, &bytes) == 0);
    assert(bytes == 16 && data[0] == -32768 && data[7] == 32512);
    free(data);
    assert(convert_pcm(raw, 1, 44100000, 44100, 16, 2, &data, &bytes) == -1);
    assert(convert_pcm(raw, 2, 0, 44100, 8, 1, &data, &bytes) == -1);
    assert(convert_pcm(raw, UINT32_MAX, 1, 44100, 8, 1, &data, &bytes) == -1);
}
