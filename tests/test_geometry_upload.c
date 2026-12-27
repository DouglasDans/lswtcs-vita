#include <assert.h>
#include "../source/reimpl/geometry_upload.h"

int main(void) {
    const unsigned array = 0x8892, dynamic = 0x88e8;
    const uintptr_t first = 0x568184;
    assert(geometry_orphan(first,array,128,NULL,dynamic));
    assert(!geometry_orphan(first,array,128,&array,dynamic));
    assert(!geometry_orphan(first,0x8893,128,NULL,dynamic));
    assert(!geometry_orphan(first,array,128,NULL,0x88e4));
    assert(!geometry_orphan(first,array,0,NULL,dynamic));
    assert(!geometry_orphan(first,array,-1,NULL,dynamic));
    assert(!geometry_orphan(0x5681a0,array,128,NULL,dynamic));
    assert(!geometry_orphan(0x56a3ac,array,128,NULL,dynamic));
    uint8_t other[GEOMETRY_BYTES] = {0};
    assert(!geometry_callback_valid(NULL,sizeof other));
    assert(!geometry_callback_valid(other,0));
    assert(!geometry_callback_valid(other,sizeof other - 1));
    assert(!geometry_callback_valid(other,sizeof other));
    return 0;
}
