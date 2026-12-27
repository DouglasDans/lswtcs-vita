#pragma once
#include <stdint.h>

enum { VITA_OUTPUT_FRAMES = 256, VITA_OUTPUT_BYTES = VITA_OUTPUT_FRAMES * 4 };

typedef struct { int32_t left, right; } MixFrame;

static inline int32_t mix_gain(int16_t sample, float gain) {
    if (!(gain > 0.001f)) return 0;
    return gain >= 0.999f ? sample : (int32_t)(sample * gain);
}

static inline void mix_add(MixFrame *frame, int16_t left, int16_t right, float gl, float gr) {
    frame->left += mix_gain(left, gl);
    frame->right += mix_gain(right, gr);
}

// Limit only after all voices have contributed, including opposite-polarity peaks.
static inline int16_t mix_output(int32_t total) {
    if (total > INT16_MAX) return INT16_MAX;
    if (total < INT16_MIN) return INT16_MIN;
    return (int16_t)total;
}

// Smooth only changes within a playing voice. New voices start at the
// requested gain, preserving the attack of short UI and pickup sounds.
typedef struct {
    float left, right, goal_l, goal_r, step_l, step_r;
    unsigned remaining;
    int started;
} GainRamp;

static inline void mix_target(GainRamp *r, float l, float right) {
    if (!r->started) {
        *r=(GainRamp){.left=l,.right=right,.goal_l=l,.goal_r=right,.started=1};
    } else if (r->goal_l!=l || r->goal_r!=right) {
        r->goal_l=l;
        r->goal_r=right;
        r->step_l=(l-r->left)/64.0f;
        r->step_r=(right-r->right)/64.0f;
        r->remaining=64;
    }
}

static inline void mix_voice(MixFrame *dst, int16_t left, int16_t right, GainRamp *r) {
    if (r->remaining) {
        if (--r->remaining) {
            r->left+=r->step_l;
            r->right+=r->step_r;
        } else {
            r->left=r->goal_l;
            r->right=r->goal_r;
        }
    }
    mix_add(dst,left,right,r->left,r->right);
}
