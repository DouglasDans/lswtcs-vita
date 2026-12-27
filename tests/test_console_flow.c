#include <assert.h>
#include <string.h>
#include "../source/console_flow.h"

int main(void) {
    unsigned char data[55*36] = {0}, original[sizeof data];
    for (int i=0; i<54; ++i) {
        uint16_t id = i == 0 ? 356 : i == 10 ? 602 : i == 53 ? 1577 : 601;
        memcpy(data+i*36, &id, 2);
        data[i*36+4] = i == 0 ? 12 : 0x51;
        data[i*36+28] = 1;
    }
    data[54*36] = data[54*36+1] = 255;
    memcpy(original,data,sizeof data);
    assert(!direct_hints(data, sizeof data-1));
    assert(!memcmp(data, original, sizeof data));
    assert(direct_hints(data,sizeof data)==53);
    assert(!direct_hints(data,sizeof data));
    for (unsigned i=0; i<sizeof data; ++i)
        assert(data[i] == (i%36 == 4 && i<54*36 ? original[i]|8 : original[i]));
    assert(pause_native_index(0)==-1);
    assert(pause_native_index(1)==2);
    assert(pause_native_index(2)==1);
    assert(pause_native_index(3)==4);
    assert(pause_native_index(4)==-1);
    assert(pause_native_index(-1)==-1);
    assert(!finish_choice(0,1,0,0));
    assert(!finish_choice(1,0,0,0));
    assert(!finish_choice(1,1,0.75f,0));
    assert(!finish_choice(1,1,0,1));
    assert(finish_choice(1,1,0,0));
    assert(finish_choice(1,1,-0.016f,0));
    assert(!finish_choice(2,2,0,0));
    assert(!finish_choice(1,1,-50,0));
    assert(hide_nav_arrow("<<",5,false));
    assert(hide_nav_arrow("<<",17,false));
    assert(!hide_nav_arrow("<<",7,false));
    assert(!hide_nav_arrow("<<",5,true));
    assert(!hide_nav_arrow("II",17,false));
}
