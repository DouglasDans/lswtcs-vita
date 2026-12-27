#include <assert.h>
#include <pthread.h>
#include "../source/frame_window.h"

static FrameTrace display, render;
static FrameWindow view;
static atomic_uint done;

static void *produce(void *unused) {
    (void)unused;
    for (unsigned i = 0; i < 100000; ++i)
        frame_record(&render, i * 33333u, i % 1700u);
    atomic_store(&done, 1);
    return NULL;
}

int main(void) {
    assert(sizeof(FrameWindow) == 4816);
    assert(frame_is_window("window"));
    assert(!frame_is_window("pbuffer"));
    assert(!frame_is_window(NULL));
    assert(!frame_read(&display, &view));
    frame_record(&display, UINT32_MAX - 10, 0);
    assert(!frame_read(&display, &view));
    frame_record(&display, 12, 0);
    assert(frame_read(&display, &view) == 2);
    assert(view.count == 1 && view.next == 1 && view.last == 12);
    assert(view.samples[0].interval == 23 && !view.samples[0].swap);
    for (unsigned i = 1; i <= 3000; ++i)
        frame_record(&display, 12 + i * 16667u + (i >= 2450 ? 70000u : 0), 0);
    assert(frame_read(&display, &view) == 3002);
    assert(view.count == 600 && view.next == 0);
    for (unsigned i = 0; i < 600; ++i) {
        assert(view.samples[i].interval == (i == 49 ? 86667 : 16667));
        assert(view.samples[i].swap == 0);
    }

    pthread_t thread;
    assert(!pthread_create(&thread, NULL, produce, NULL));
    do {
        if (frame_read(&render, &view)) {
            unsigned end = view.last / 33333u + 1;
            for (unsigned i = 0; i < view.count; ++i) {
                assert(view.samples[i].interval == 33333u);
                assert(view.samples[i].swap == (end - view.count + i) % 1700);
            }
        }
    } while (!atomic_load(&done));
    assert(!pthread_join(thread, NULL));
    assert(frame_read(&render, &view));
    assert(view.last == 99999u * 33333u && view.count == 600);
    return 0;
}
