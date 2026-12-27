#include <assert.h>
#include "../source/extras_legend.h"

static int queries;
static int restricted(int row, unsigned flags) {
    assert(row >= 0 && row < 44 && flags == 0x200000);
    ++queries;
    return row == 43 ? (int)flags : 0;
}

int main(void) {
    char *table[1805] = {[727]="Back",[832]="Change"};
    char line[112];
    uint32_t owned[2] = {1u | (1u<<31), 1u | (1u<<11)};
    for (int i=0; i<44; ++i) {
        bool available=i==0 || i==31 || i==32 || i==43;
        assert(extras_legend(line,sizeof line,table,i,owned,0,restricted));
        assert(!strcmp(line,available ? "X  Change      O  Back" : "O  Back"));
    }
    assert(!queries);
    face_font_ready=true;
    assert(extras_legend(line,sizeof line,table,43,owned,1,restricted));
    assert(!strcmp(line,FACE_CIRCLE "  Back"));
    assert(extras_legend(line,sizeof line,table,31,owned,1,restricted));
    assert(!strcmp(line,FACE_CROSS "  Change      " FACE_CIRCLE "  Back"));
    assert(extras_legend(line,sizeof line,table,1,owned,1,restricted));
    assert(!strcmp(line,FACE_CIRCLE "  Back"));
    assert(queries==2);
    assert(!extras_legend(line,sizeof line,table,-1,owned,1,restricted));
    assert(!extras_legend(line,sizeof line,table,44,owned,1,restricted));
    volatile size_t short_buffer=5;
    assert(!extras_legend(line,short_buffer,table,0,owned,0,restricted));
    table[832]=NULL;
    assert(extras_legend(line,sizeof line,table,0,owned,0,restricted));
    assert(!strcmp(line,FACE_CIRCLE "  Back"));
    table[727]=NULL;
    assert(!extras_legend(line,sizeof line,table,0,owned,0,restricted));
    return 0;
}
