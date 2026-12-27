#include <assert.h>
#include "../source/lift_route.h"

int main(void) {
    static unsigned char giz[LIFT_GIZ];
    const unsigned offsets[]={11505,11652,12083,12232,13104,13239,13374,13509};
    for (unsigned i=0;i<8;i++) giz[offsets[i]]=6;
    giz[10947]=132;
    assert(!lift_targets(NULL,LIFT_GIZ));
    assert(!lift_targets(giz,LIFT_GIZ-1));
    giz[13509]=5;
    assert(!lift_targets(giz,LIFT_GIZ) && giz[11505]==6);
    giz[13509]=6;
    assert(lift_targets(giz,LIFT_GIZ));
    for (unsigned i=0;i<8;i++) assert(giz[offsets[i]]==5);
    assert(giz[10947]==132 && !lift_targets(giz,LIFT_GIZ));
}
