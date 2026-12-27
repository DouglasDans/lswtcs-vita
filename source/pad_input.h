#pragma once

#include <math.h>
#include <stdbool.h>
#include <stdint.h>

typedef struct { float x, y; } PadAxis;

// AJ170's LSWTCS calibration: circular deadzone, square output for full diagonals.
static inline PadAxis pad_axis(uint8_t raw_x, uint8_t raw_y) {
    float x = raw_x ? (float)raw_x - 128 : -127;
    float y = raw_y ? (float)raw_y - 128 : -127;
    float radius = sqrtf(x*x + y*y) / 127.0f;
    if (radius <= .18f) return (PadAxis){0, 0};
    float travel = fminf(1, (radius - .18f) / (.72f - .18f));
    float peak = fmaxf(fabsf(x), fabsf(y));
    return (PadAxis){(x / peak) * travel, (y / peak) * travel};
}
