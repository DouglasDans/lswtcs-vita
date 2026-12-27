#include <assert.h>
#include "../source/controller_ui.h"

int main(void) {
    // Ignore the mobile overlay, never the world or cutscene input path.
    assert(hide_virtual_arrow("<<", 1, false, true));
    assert(hide_virtual_arrow("<<", 12, false, true));
    assert(hide_virtual_arrow("<<", 18, false, true));
    assert(!hide_virtual_arrow("<<", 18, false, false));
    assert(!hide_virtual_arrow("<<", 18, true, true));
    assert(hide_virtual_arrow(">", 27, true, true));
    assert(!hide_virtual_arrow("II", -1, true, true));
    assert(!hide_virtual_arrow("<<", 7, false, true));
    assert(!hide_virtual_arrow(NULL, 1, false, true));
    assert(touch_ring_site(0x4701e4));
    assert(touch_ring_site(0x5b66c0));
    assert(touch_ring_site(0x5b6910));
    assert(!touch_ring_site(0x470158));
    assert(!touch_ring_site(0));
    assert(main_options_action(1,2,1,0,true));
    assert(!main_options_action(1,2,1,1,true));
    assert(!main_options_action(1,2,0,0,true));
    assert(!main_options_action(1,3,1,0,true));
    assert(!main_options_action(2,2,1,0,true));
    assert(!main_options_action(1,2,1,0,false));
    char *table[1805] = {0};
    char buf[90];
    table[726]="Select";
    table[727]="Back";
    table[709]="Exit";
    for (int i=15; i<=18; ++i) {
        if (i == 17) continue;
        assert(controller_legend(buf,sizeof buf,table,i,1,0,726,727));
        assert(!strcmp(buf,"X  Select      O  Back"));
    }
    assert(controller_legend(buf,sizeof buf,table,8,1,0,726,709));
    assert(!strcmp(buf,"X  Select      O  Exit"));
    assert(!controller_legend(buf,sizeof buf,table,17,1,0,726,709));
    assert(!controller_legend(buf,sizeof buf,table,8,0,0,726,709));
    assert(!controller_legend(buf,sizeof buf,table,8,1,1,726,709));
    assert(!controller_legend(buf,sizeof buf,table,8,1,0,-1,709));
    assert(!controller_legend(buf,sizeof buf,table,8,1,0,726,1805));
    assert(!controller_legend(buf,sizeof buf,table,8,1,0,726,728));
    assert(!controller_legend(buf,3,table,8,1,0,726,709));
    assert(!controller_legend(buf,sizeof buf,NULL,8,1,0,726,709));
}
