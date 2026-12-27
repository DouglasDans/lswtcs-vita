#include <assert.h>
#include <stdint.h>
#include <string.h>
typedef struct { uintptr_t text_base; } so_module;
static uintptr_t so_symbol(so_module *m,const char *key) { (void)m; (void)key; return 0; }
static uintptr_t *hud_slot(so_module *m,uintptr_t addr) { (void)m; (void)addr; return NULL; }
#include "../source/hub_lookup.h"

static int original(int id,void *list,int length) {
    (void)id; (void)list; (void)length;
    return -9;
}

int main(void) {
    so_module no_symbols={0};
    assert(!install_hub_lookup(&no_symbols));
    unsigned char data[5*28]={0},other[28]={2};
    int16_t ids[]={2,-1,2,383,400};
    for (unsigned i=0;i<5;++i) memcpy(data+28*i,ids+i,2);
    unsigned char *table=data,*temp=other;
    int count=5,level=0,mode=0;
    hub_lookup=(HubLookup){.entries=&table,.count=&count,.temp=&temp,
                           .level=&level,.mode=&mode,.find=original};
    HubIndex index={0};
    assert(hub_find(0x188848,2,NULL,0)==-9);
    hub_scan=&index;
    assert(hub_find(0x188844,2,NULL,0)==-9);
    assert(hub_find(0x188848,2,other,1)==-9);
    assert(hub_find(0x188848,2,NULL,1)==-9);
    assert(hub_find(0x188848,-1,NULL,0)==-9);
    assert(hub_find(0x188848,400,NULL,0)==-9);
    assert(temp==other);
    assert(hub_find(0x188848,2,NULL,0)==0 && temp==data);
    assert(hub_find(0x188848,383,NULL,0)==3 && temp==data+84);
    assert(hub_find(0x188848,1,NULL,0)==-1 && !temp);
    level=1;
    assert(hub_find(0x188848,2,NULL,0)==-9);
    level=0; mode=1;
    assert(hub_find(0x188848,2,NULL,0)==-9);
    mode=0;
    count=4;
    assert(hub_find(0x188848,2,NULL,0)==-9);
    count=5; table=other;
    assert(hub_find(0x188848,2,NULL,0)==-9);
    table=data; data[0]=5;
    assert(hub_find(0x188848,2,NULL,0)==-9);
    index=(HubIndex){0};
    assert(hub_find(0x188848,2,NULL,0)==2 && temp==data+56);
    index=(HubIndex){0};
    count=256;
    assert(hub_find(0x188848,2,NULL,0)==-9);
    count=0;
    assert(hub_find(0x188848,2,NULL,0)==-9);
    count=5; table=NULL;
    assert(hub_find(0x188848,2,NULL,0)==-9);
    hub_scan=NULL;
    return 0;
}
