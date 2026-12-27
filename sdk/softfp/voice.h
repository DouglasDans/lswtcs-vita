#pragma once
#include <stdbool.h>
#include <stdint.h>

// All accesses are serialized by the OpenSL player object lock.
typedef struct {
    uint32_t drained_at;
    bool pending;
} VoiceEnd;

static inline void voice_cancel(VoiceEnd *v) {
    v->pending = false;
}

static inline void voice_drained(VoiceEnd *v, uint32_t now_us) {
    v->drained_at = now_us;
    v->pending = true;
}

static inline bool voice_due(VoiceEnd *v, uint32_t now_us, bool eligible) {
    if (!eligible) voice_cancel(v);
    if (!v->pending || (uint32_t)(now_us - v->drained_at) < 12000u) return false;
    voice_cancel(v);
    return true;
}

// A pause does not invalidate the last drained buffer. Retain the event
// until playback resumes, unless the queue or callback has been invalidated.
// The 12 ms grace period measures wall time since the last buffer drained.
static inline bool voice_notify(VoiceEnd *v, uint32_t now_us, bool playing,
                                bool paused, bool eligible) {
    if (paused && eligible) return false;
    return voice_due(v, now_us, playing && eligible);
}
