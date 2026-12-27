#include <assert.h>
#include "../source/expanded_scripts.h"

int main(void) {
    static char raw[13894];
    char out[16];
    HubSlice valid[]={{0,2,2},{2,1,1}};
    assert(hub_copy(out,5,"abc",3,valid,2));
    assert(!memcmp(out,"ababc",5));
    assert(!hub_copy(out,4,"abc",3,valid,2));
    assert(!hub_copy(out,6,"abc",3,valid,2));
    assert(!hub_copy(out,5,"abc",2,valid,2));
    valid[0].count=0;
    assert(!hub_copy(out,1,"abc",3,valid,2));
    assert(!expanded_script(raw,sizeof raw).bytes);
    assert(!expanded_script(NULL,sizeof raw).bytes);
}
