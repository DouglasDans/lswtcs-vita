#include <assert.h>
#include "../source/console_values.h"
int main(void) {
    const char *hoth="levels/episode_v/hothbattle/hothbattle_a/hothbattle_a.txt";
    char lines[]="lowendfarclip 60\r\nlowendfogstart 40\r\nlowendparticlethin 10\r\nfarclip_pc 1000\r\n";
    assert(!console_text(hoth,18788,lines,sizeof lines-1));
    assert(!console_text("other",18789,lines,sizeof lines-1));
    assert(console_text(hoth,18789,lines,sizeof lines-1)==3);
    assert(!strstr(lines,"lowend") && strstr(lines,"farclip_pc 1000\r\n"));
    assert(!console_text(hoth,18789,lines,sizeof lines-1));
    char similar[]="lowendfarclip 600\r\nlowendfogstart 4\r\nlowendparticlethin 1";
    assert(!console_text(hoth,18789,similar,sizeof similar-1));
    const char *death="levels/episode_iv/deathstarbattle/deathstarbattle_d/deathstarbattle_d.txt";
    char data[]="nearclip_360 0.9\r\nnearclip_pc 0.9\r\nnearclip_psp 0.9\r\n";
    assert(console_text(death,48723,data,sizeof data-1)==2);
    assert(!strcmp(data,"nearclip_360 0.18\nnearclip_pc 0.18\nnearclip_psp 0.9\r\n"));
    assert(!console_text(death,48723,data,sizeof data-1));
    char short_line[]="nearclip_pc 0.9\n";
    assert(!console_text(death,48723,short_line,sizeof short_line-1));
    return 0;
}
