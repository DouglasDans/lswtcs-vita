#include <assert.h>
#include "../source/manual_hints.h"

int main(void) {
    ManualHints catalog={.ids={{602,1524,643,1565},{1521,1523,1543,1577}},.count={4,4}};
    static char *t[1805];
    uint16_t ids[54];
    t[602]=t[1524]="Tag";
    t[643]=t[1565]="Metal";
    t[1521]=t[1523]="Move";
    t[1543]=t[1577]="Double jump";
    t[642]="True Jedi";t[619]="Sith";t[655]="AT-AT";
    assert(manual_items(&catalog,t,0,ids)==4);
    assert(ids[0]==602 && ids[1]==642 && ids[2]==643 && ids[3]==619);
    assert(manual_items(&catalog,t,1,ids)==4);
    assert(ids[0]==1521 && ids[1]==642 && ids[2]==1543 && ids[3]==655);
    assert(t[602]==t[1524] && catalog.ids[0][1]==1524);
    t[642]="[X]";t[619]="%s";
    assert(manual_items(&catalog,t,0,ids)==4 && ids[1]==1524 && ids[3]==1565);
    t[642]="True Jedi";t[1524]="Different";t[619]=NULL;
    assert(manual_items(&catalog,t,0,ids)==4 && ids[1]==1524 && ids[3]==1565);
    t[602]=NULL;
    assert(manual_items(&catalog,t,0,ids)==3 && ids[0]==1524);
    return 0;
}
