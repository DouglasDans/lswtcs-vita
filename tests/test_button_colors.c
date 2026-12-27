#include <assert.h>
#include "../source/button_colors.h"

int main(void) {
    // Letter, spaces, four face buttons, two shoulders and another letter.
    const uint16_t line[]={65,32,4,3,32,5,6,1,2,90,0};
    _Alignas(16) unsigned char buffer[16+48*24];
    unsigned char original[sizeof buffer];
    for (unsigned half=0;half<2;++half) for (unsigned bright=0;bright<2;++bright) {
        memset(buffer,0x2b,sizeof buffer);
        buffer[0]=4; buffer[1]=buffer[2]=buffer[3]=0;
        buffer[10]=48; buffer[11]=0;
        for (unsigned i=0;i<48;++i) {
            unsigned char *color=buffer+16+24*i+12;
            color[0]=12; color[1]=45; color[2]=117; color[3]=i+63;
        }
        memcpy(original,buffer,sizeof buffer);
        assert(!tint_buttons(buffer+10,buffer+sizeof buffer-1,line,half,bright));
        assert(!tint_buttons(buffer+10,buffer+sizeof buffer,line+2,half,bright));
        assert(!memcmp(buffer,original,sizeof buffer));
        assert(tint_buttons(buffer+10,buffer+sizeof buffer,line,half,bright));
        for (unsigned i=0;i<sizeof buffer;++i) {
            bool icon=i>=16+144 && i<16+7*144 && (i-16)%24>=12 && (i-16)%24<15;
            assert(buffer[i]==(icon?(255u>>(half+1-bright)):original[i]));
        }
    }
    const uint16_t black[]={3,0};
    memset(buffer,0,sizeof buffer);
    buffer[0]=4; buffer[10]=6; buffer[31]=0x80;
    memcpy(original,buffer,sizeof buffer);
    assert(tint_buttons(buffer+10,buffer+16+144,black,false,true));
    assert(!memcmp(buffer,original,sizeof buffer));
    buffer[10]=7;
    assert(!tint_buttons(buffer+10,buffer+16+144,black,false,true));
    buffer[10]=6; buffer[0]=2;
    assert(!tint_buttons(buffer+10,buffer+16+144,black,false,true));
    assert(!tint_buttons(NULL,NULL,NULL,false,true));
}
