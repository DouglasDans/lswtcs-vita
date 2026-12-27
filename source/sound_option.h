#pragma once
static inline int sound_step(int level, int left, int right) {
    if (!!left == !!right) return level;
    if (left) return level > 0 ? level - 1 : 0;
    return level < 10 ? level + 1 : 10;
}

static inline float sound_gain(float original, int level) {
    // Rounded steps keep the same gain on targets that reassociate
    // floating point products. In particular, level 5 halves the signal.
    static const float steps[]={0.f,.1f,.2f,.3f,.4f,.5f,.6f,.7f,.8f,.9f};
    if (level<=0) return 0.f;
    return level>=10?original:original*steps[level];
}
