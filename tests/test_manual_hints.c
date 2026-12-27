#include <assert.h>
#include <string.h>
#include "../source/manual_hints.h"
#include "../source/console_flow.h"

static void set_row(unsigned char *data, int i, uint16_t id, uint16_t alt, unsigned flags) {
    unsigned char *p=data+36*i;
    memcpy(p,&id,2); memcpy(p+2,&alt,2); p[4]=flags;
}

int main(void) {
    unsigned char rows[55*36]={0}, snapshot[sizeof rows];
    char *strings[1805]={0};
    for (int i=0; i<54; ++i) set_row(rows,i,601,375,0x20);
    set_row(rows,0,356,356,12);
    set_row(rows,1,601,375,0);
    set_row(rows,2,1521,1521,16);
    set_row(rows,10,602,0xffff,0);
    set_row(rows,35,1524,1524,0);
    set_row(rows,40,1561,1561,8);
    set_row(rows,53,1577,1577,16);
    set_row(rows,54,0xffff,0,0);
    for (int i=1; i<1805; ++i) strings[i]="present";
    ManualHints index={0};
    uint16_t ids[54];
    assert(!manual_index(&index,rows,sizeof rows-1));
    assert(!manual_index(&index,NULL,sizeof rows));
    memcpy(snapshot,rows,sizeof rows);
    assert(manual_index(&index,rows,sizeof rows));
    assert(!memcmp(snapshot,rows,sizeof rows));
    assert(direct_hints(rows,sizeof rows)==52);
    memcpy(snapshot,rows,sizeof rows);
    assert(manual_items(&index,strings,0,ids)==3);
    assert(ids[0]==601 && ids[1]==602 && ids[2]==1524);
    assert(manual_items(&index,strings,1,ids)==4);
    assert(ids[0]==375 && ids[1]==1521 && ids[2]==1524 && ids[3]==1577);
    strings[602]=NULL;
    assert(manual_items(&index,strings,0,ids)==2 && ids[1]==1524);
    strings[601]="";
    assert(manual_items(&index,strings,0,ids)==1 && ids[0]==1524);
    assert(manual_items(&index,NULL,0,ids)==0);
    assert(manual_items(&index,strings,-1,ids)==0);
    assert(manual_items(&index,strings,2,ids)==0);
    assert(!memcmp(snapshot,rows,sizeof rows));
    assert(!manual_index(&index,rows,sizeof rows));
    set_row(rows,1,1805,375,0);
    assert(!manual_index(&index,rows,sizeof rows));
    for (int n=0;n<=54;++n) {
        int last=n?n-1:0;
        assert(manual_move(0,n,1,0)==0);
        assert(manual_move(last,n,0,1)==last);
        assert(manual_move(last,n,1,1)==last);
        assert(manual_move(99,n,0,0)==last);
    }
    assert(manual_move(2,5,1,0)==1 && manual_move(2,5,0,1)==3);
    return 0;
}
