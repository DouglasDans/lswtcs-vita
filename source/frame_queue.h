#pragma once
#include "frame_window.h"
#include "frame_context.h"

// One input producer and one startup-thread consumer. Hold a slot until both
// files have been written. Drop diagnostics, never button events, on overflow.
typedef struct {
    FrameWindow render, display;
    FrameContext info;
    unsigned display_head;
} FrameCapture;
enum { CAPTURE_SLOTS=4 };
typedef struct {
    atomic_uint written, drained;
    FrameCapture slots[CAPTURE_SLOTS];
} FrameQueue;

static inline FrameCapture *frame_reserve(FrameQueue *q) {
    unsigned w=atomic_load_explicit(&q->written,memory_order_relaxed);
    if (w-atomic_load_explicit(&q->drained,memory_order_acquire)>=CAPTURE_SLOTS) return NULL;
    return &q->slots[w%CAPTURE_SLOTS];
}
static inline void frame_publish(FrameQueue *q) {
    atomic_fetch_add_explicit(&q->written,1,memory_order_release);
}
static inline const FrameCapture *frame_pending(FrameQueue *q) {
    unsigned r=atomic_load_explicit(&q->drained,memory_order_relaxed);
    if (r==atomic_load_explicit(&q->written,memory_order_acquire)) return NULL;
    return &q->slots[r%CAPTURE_SLOTS];
}
static inline void frame_release(FrameQueue *q) {
    atomic_fetch_add_explicit(&q->drained,1,memory_order_release);
}
