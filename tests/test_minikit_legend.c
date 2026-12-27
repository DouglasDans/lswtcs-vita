#include <assert.h>
#include "../source/minikit_legend.h"

int main(void) {
    unsigned char packet[6] = {0,0,0,0,1,0}, data[156*4]={0};
    const unsigned char *areas=data;
    int count=4,current=2,left=5,right=10;
    int16_t exit_id=709;
    float wait=0;
    KitDisplay k={packet,&wait,&left,&right,&count,&current,&areas,&exit_id};
    char *table[833]={[709]="Exit",[832]="Change"};
    char line[112];
    assert(kit_controls(&k,table,false,false));
    assert(kit_labels(line,sizeof line,&k,table));
    assert(!strcmp(line,"O  Exit"));
    data[2*156+122]=data[3*156+122]=16;
    assert(kit_labels(line,sizeof line,&k,table));
    assert(!strcmp(line,"L R  Change      O  Exit"));
    face_font_ready=true;
    atomic_store(&shoulder_font_ready,true);
    assert(kit_labels(line,sizeof line,&k,table));
    assert(!strcmp(line,"\xc2\xb6 |  Change      " FACE_CIRCLE "  Exit"));
    current=-1;
    assert(kit_labels(line,sizeof line,&k,table) && !strcmp(line,FACE_CIRCLE "  Exit"));
    current=2;
    left=0;
    assert(kit_labels(line,sizeof line,&k,table) && !strcmp(line,FACE_CIRCLE "  Exit"));
    left=5;
    wait=1;
    assert(kit_controls(&k,table,false,false) && !kit_labels(line,sizeof line,&k,table));
    wait=-0.01f;
    assert(kit_labels(line,sizeof line,&k,table));
    assert(!kit_controls(&k,table,true,false) && !kit_controls(&k,table,false,true));
    packet[5]=1;
    assert(!kit_controls(&k,table,false,false));
    packet[5]=0;
    exit_id=727;
    assert(!kit_controls(&k,table,false,false));
    exit_id=709;
    table[709]=NULL;
    assert(!kit_controls(&k,table,false,false));
    return 0;
}
