#pragma once
#include <stdint.h>

enum { FRAME_COUNT=600 };
typedef struct { uint32_t interval, swap; } FrameSample;
typedef struct {
    FrameSample samples[FRAME_COUNT];
    uint32_t next, count, last, started;
} FrameWindow;

static inline void frame_add(FrameWindow *w, uint32_t before, uint32_t after) {
    if (w->started) {
        w->samples[w->next]=(FrameSample){after-w->last, after-before};
        w->next=(w->next+1)%FRAME_COUNT;
        if (w->count<FRAME_COUNT) ++w->count;
    }
    w->last=after;
    w->started=1;
}

#include <stdbool.h>
#include <stdatomic.h>
#include <string.h>

_Static_assert(sizeof(FrameWindow) == 4816, "frames25 snapshot ABI");
_Static_assert(ATOMIC_INT_LOCK_FREE == 2, "display callback needs lock-free timestamps");

static inline bool frame_is_window(const char *surface) {
    // eglCreateWindowSurface and eglCreatePbufferSurface return tagged strings.
    return surface && surface[0] == 'w';
}

// One producer per trace (serialized EGL swaps or the GXM display callback).
// Extra slots keep the writer clear of the reader's 601 most recent timestamps.
// The input thread alone reconstructs the portable window and does file I/O.
enum { TRACE_SIZE = 1024 };
typedef struct {
    atomic_uint after[TRACE_SIZE], swap[TRACE_SIZE], head;
} FrameTrace;

static inline void frame_record(FrameTrace *t, uint32_t after, uint32_t swap) {
    unsigned h = atomic_load_explicit(&t->head, memory_order_relaxed);
    unsigned i = h % TRACE_SIZE;
    atomic_store_explicit(&t->swap[i], swap, memory_order_release);
    atomic_store_explicit(&t->after[i], after, memory_order_release);
    // Keep 'full' on sequence wrap, preserving the power-of-two index.
    unsigned next = h + 1;
    atomic_store_explicit(&t->head, next ? next : TRACE_SIZE, memory_order_release);
}

// Return the exact published sequence sampled, or zero for no usable window.
static inline unsigned frame_read(const FrameTrace *t, FrameWindow *w) {
    for (unsigned attempt = 0; attempt < 3; ++attempt) {
        unsigned h = atomic_load_explicit(&t->head, memory_order_acquire);
        if (h < 2) return 0;
        unsigned n = h > FRAME_COUNT ? FRAME_COUNT + 1 : h;
        memset(w, 0, sizeof(*w));
        for (unsigned j = h - n; j < h; ++j) {
            unsigned i = j % TRACE_SIZE;
            uint32_t end = atomic_load_explicit(&t->after[i], memory_order_acquire);
            uint32_t swap = atomic_load_explicit(&t->swap[i], memory_order_acquire);
            frame_add(w, end - swap, end);
        }
        // If the writer advanced, retry rather than risk a torn sample.
        if (atomic_load_explicit(&t->head, memory_order_acquire) == h) return h;
    }
    return 0;
}
