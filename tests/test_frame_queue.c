#include <assert.h>
#include <pthread.h>
#include "../source/frame_queue.h"

static FrameQueue q;
static void *writer(void *arg) {
    (void)arg;
    for (unsigned i=1;i<=2000;i++) {
        const FrameCapture *c;
        while (!(c=frame_pending(&q))) {}
        assert(c->info.built==i && c->render.last==i && c->display.last==i+1);
        frame_release(&q);
    }
    return NULL;
}
int main(void) {
    atomic_store(&q.written,UINT32_MAX-1);
    atomic_store(&q.drained,UINT32_MAX-1);
    assert(!frame_pending(&q));
    for (unsigned i=0;i<CAPTURE_SLOTS;i++) {
        FrameCapture *c=frame_reserve(&q);
        assert(c);
        c->render.last=i;
        assert(!i || !frame_pending(&q)->render.last);
        frame_publish(&q);
    }
    assert(!frame_reserve(&q));
    for (unsigned i=0;i<CAPTURE_SLOTS;i++) {
        assert(frame_pending(&q)->render.last==i);
        frame_release(&q);
    }
    assert(!frame_pending(&q));
    pthread_t t;
    assert(!pthread_create(&t,NULL,writer,NULL));
    for (unsigned i=1;i<=2000;i++) {
        FrameCapture *c;
        while (!(c=frame_reserve(&q))) {}
        c->info.built=i;
        c->render.last=i;
        c->display.last=i+1;
        frame_publish(&q);
    }
    assert(!pthread_join(t,NULL));
    assert(!frame_pending(&q));
    return 0;
}
