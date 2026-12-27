#include <assert.h>
#include "../source/console_flow.h"

int main(void) {
    unsigned char table[55*36]={0};
    uint32_t pulse=0x12345678;
    for (int i=35;i<=36;++i) {
        uint16_t id=1524+i-35;
        memcpy(table+36*i,&id,2);
        memcpy(table+36*i+2,&id,2);
        memcpy(table+36*i+24,&pulse,4);
        table[36*i+20]=7;
    }
    assert(!remove_portrait_pulses(table,sizeof table-1,pulse));
    assert(!remove_portrait_pulses(table,sizeof table,pulse+1));
    table[36*36+2]=0;
    assert(!remove_portrait_pulses(table,sizeof table,pulse));
    table[36*36+2]=table[36*36];
    assert(remove_portrait_pulses(table,sizeof table,pulse));
    for (int i=35;i<=36;++i) {
        assert(table[36*i+20]==7);
        assert(!memcmp(table+36*i+24,"\0\0\0",4));
    }
    assert(!remove_portrait_pulses(table,sizeof table,pulse));
}
