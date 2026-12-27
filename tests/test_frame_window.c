#include <assert.h>
#include "../source/frame_window.h"
int main(void) {
    FrameWindow w={0};
    frame_add(&w, UINT32_MAX-10, UINT32_MAX-5);
    assert(!w.count);
    frame_add(&w, 3, 9);
    assert(w.count==1 && w.samples[0].interval==15 && w.samples[0].swap==6);
    for (unsigned i=1;i<=FRAME_COUNT;++i) frame_add(&w,10+2*i,11+2*i);
    assert(w.count==FRAME_COUNT && w.next==1);
    assert(w.samples[w.next].interval==4 && w.samples[0].interval==2);
}
