#include <assert.h>
#include "../source/utils/shader_bank.h"

static void put32(void *p,uint32_t x) { memcpy(p,&x,4); }
static void seal(unsigned char *bytes) {
    put32(bytes+12,crc32(0,bytes+16,56));
}

int main(void) {
    unsigned char data[72]="GXB1";
    put32(data+4,2);put32(data+8,sizeof data);
    put32(data+16,2);put32(data+24,48);put32(data+28,12);
    put32(data+36,0x80000000u);put32(data+40,60);put32(data+44,12);
    memcpy(data+48,"GXP",3);put32(data+56,12);
    memcpy(data+60,"GXP",3);put32(data+68,12);
    seal(data);
    ShaderBank bank={0};
    assert(!shader_lookup(&bank,0).data);
    assert(shader_open(&bank,data,sizeof data));
    assert(shader_lookup(&bank,2).data==data+48);
    ShaderEntry last=shader_lookup(&bank,UINT64_C(1)<<63);
    assert(last.data==data+60 && last.size==12);
    assert(!shader_lookup(&bank,0).data && !shader_lookup(&bank,3).data);
    assert(!shader_lookup(&bank,UINT64_MAX).data);
    assert(!shader_open(&bank,data,sizeof data-1) && !bank.count);
    data[66]^=1;
    assert(!shader_open(&bank,data,sizeof data));
    data[66]^=1;
    put32(data+40,48);seal(data);
    assert(!shader_open(&bank,data,sizeof data));
    put32(data+40,60);put32(data+36,0);seal(data);
    assert(!shader_open(&bank,data,sizeof data));
    put32(data+36,1);put32(data+28,UINT32_MAX);seal(data);
    assert(!shader_open(&bank,data,sizeof data));
    put32(data+28,12);data[60]=0;seal(data);
    assert(!shader_open(&bank,data,sizeof data));
    assert(!shader_open(&bank,NULL,0) && !bank.data);
}
