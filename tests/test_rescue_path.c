#include <assert.h>
#include "../source/rescue_path.h"

int main(void) {
    static unsigned char pack[21554], before[21554];
    uint32_t fields[]={0x1234567a,9,sizeof pack};
    memcpy(pack,fields,sizeof fields);
    memcpy(before,pack,sizeof pack);
    assert(!rescue_path(NULL,0));
    assert(!rescue_path(pack,sizeof pack-1));
    assert(!rescue_path(pack,sizeof pack));
    assert(!memcmp(before,pack,sizeof pack));
    unsigned char edge[]={41,0,42,0,43,0,84,0,85,0};
    assert(rescue_edge(edge) && edge[0]==41);
    assert(!rescue_edge(edge+2));
    assert(rescue_edge(edge+4) && edge[4]==42);
    assert(rescue_edge(edge+6) && edge[6]==83);
    assert(!rescue_edge(edge+8));
}
