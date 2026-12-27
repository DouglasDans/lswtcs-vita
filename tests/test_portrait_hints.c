#include <assert.h>
#include <string.h>
#include "../source/portrait_hints.h"

static int connected=1, mode, allowed=1, visits;
static int controller(void) { return connected; }
static int condition(unsigned char *hint) { assert(hint); ++visits; return allowed; }
static void entry(unsigned char *h,uint16_t id,uint32_t check) {
    memcpy(h,&id,2); memcpy(h+2,&id,2);
    h[4]=8;
    memcpy(h+20,&check,4);
}

int main(void) {
    unsigned char rows[55*36]={0}, copy[sizeof rows];
    unsigned char *tag=rows+10*36,*story=rows+35*36,*freeplay=rows+36*36;
    uint32_t base=0x98000000;
    entry(tag,602,base+0x1b7e44);
    entry(story,1524,base+0x29e640);
    entry(freeplay,1525,base+0x29e640);
    assert(portrait_rows_match(rows,sizeof rows,base));
    assert(!portrait_rows_match(rows,sizeof rows-1,base));
    assert(!portrait_rows_match(NULL,sizeof rows,base));
    assert(!portrait_rows_match(rows,sizeof rows,base+4));
    for (int i=0; i<3; ++i) {
        unsigned char *h=i==0 ? tag : i==1 ? story : freeplay;
        const int fields[]={0,2,4,20};
        for (unsigned j=0;j<sizeof fields/sizeof *fields;++j) {
            h[fields[j]]^=8;
            assert(!portrait_rows_match(rows,sizeof rows,base));
            h[fields[j]]^=8;
        }
    }
    char *strings[1526]={[602]="Tag",[1524]="Tag",[1525]="Toggle"}, **table=strings;
    portrait_hints=(PortraitHints){rows,condition,controller,&mode,&table};
    memcpy(copy,rows,sizeof rows);
    assert(automatic_portrait_hint(story)==1);
    assert(automatic_portrait_hint(freeplay)==1);
    allowed=0;
    assert(automatic_portrait_hint(story)==0 && visits==3);
    allowed=1;
    assert(!memcmp(copy,rows,sizeof rows));
    tag[4]|=0x40;
    memcpy(copy,rows,sizeof rows);
    assert(automatic_portrait_hint(story)==0);
    assert(automatic_portrait_hint(freeplay)==1);
    assert(!memcmp(copy,rows,sizeof rows));
    mode=1;
    assert(automatic_portrait_hint(story)==1);
    mode=0; connected=0;
    assert(automatic_portrait_hint(story)==1);
    connected=1;
    strings[602]="Different";
    assert(automatic_portrait_hint(story)==1);
    strings[602]=NULL;
    assert(automatic_portrait_hint(story)==1);
    strings[602]="Tag";
    tag[4]=8;
    // Tag_DoneFirst can complete a hint before it was ever drawn.
    tag[28]=1;
    assert(automatic_portrait_hint(story)==1);
    tag[28]=0;
    assert(automatic_portrait_hint(story)==1);
    story[4]|=0x40;
    assert(automatic_portrait_hint(story)==0);
    assert(automatic_portrait_hint(freeplay)==1);
    freeplay[4]|=0x40;
    assert(automatic_portrait_hint(freeplay)==0);
    assert(automatic_portrait_hint(tag)==1);
    story[4]&=0xbd; freeplay[4]&=0xbd;
    assert(automatic_portrait_hint(story)==1 && automatic_portrait_hint(freeplay)==1);
    return 0;
}
