// VitaLab PCM conversion for the pinned OpenSL ES implementation.
#pragma once
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static inline int32_t read_sample(const uint8_t *p, unsigned bits)
{
    if (bits == 8)
        return ((int32_t)*p - 128) * 256;
    int16_t sample;
    memcpy(&sample, p, sizeof sample);
    return sample;
}

// OpenSL input is in millihertz. Output uses the device rate in hertz.
// Return -1 for invalid input and -2 for allocation failure.
static int convert_pcm(const void *src, uint32_t size, uint32_t input_mhz,
                       int output_hz, int bits, int channels,
                       int16_t **converted, uint32_t *bytes)
{
    if (!src || !size || !input_mhz || output_hz <= 0 || output_hz > 384000 ||
        (bits != 8 && bits != 16) || (channels != 1 && channels != 2))
        return -1;
    const unsigned width = bits / 8, stride = channels * width;
    if (size % stride)
        return -1;
    const uint32_t input_frames = size / stride;
    const uint64_t rate = (uint64_t)output_hz * 1000;
    const uint64_t count = (input_frames * rate + input_mhz - 1) / input_mhz;
    if (count > UINT32_MAX / 4)
        return -1;
    int16_t *out = malloc(count * 4);
    if (!out)
        return -2;

    const uint64_t step = ((uint64_t)input_mhz << 32) / rate;
    uint64_t phase = 0;
    for (uint32_t i = 0; i < count; ++i, phase += step) {
        const unsigned index = phase >> 32;
        const int32_t frac = (phase >> 16) & 65535;
        const uint8_t *a = (const uint8_t *)src + index * stride;
        const uint8_t *b = index + 1 < input_frames ? a + stride : a;
        for (int c = 0; c < channels; ++c) {
            const int32_t lo = read_sample(a + c * width, bits);
            const int32_t hi = read_sample(b + c * width, bits);
            out[i * 2 + c] = lo + (((int64_t)(hi - lo) * frac) >> 16);
        }
        if (channels == 1)
            out[i * 2 + 1] = out[i * 2];
    }
    *converted = out;
    *bytes = count * 4;
    return 0;
}
