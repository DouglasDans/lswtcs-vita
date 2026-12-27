#include <assert.h>
#include "../source/console_values.h"
int main(void) {
    char story[512]="story_coins 2000";
    const char *pod="levels/episode_i/podrace/podrace.txt";
    assert(!value_line(pod,861,story,16,sizeof story));
    assert(!value_line("levels/areas.txt",860,story,16,sizeof story));
    assert(!value_line(pod,860,story,16,16));
    assert(value_line(pod,860,story,16,sizeof story)==17);
    assert(!strcmp(story,"story_coins 45000"));
    assert(!value_line(pod,860,story,17,sizeof story));
    char body[]="hit_points=3";
    assert(value_line("chars\\bodyguard\\bodyguard.txt",1913,body,12,12)==12);
    assert(!strcmp(body,"hit_points=5"));
    char wrong[]="hit_points=33";
    assert(!value_line("chars/bodyguard/bodyguard.txt",1913,wrong,13,13));
    char raw[]="story_coins 2000 //_TOUSHSCREEN//45000\r\nfreeplay_coins 2000 //_TOUSHSCREEN//45000\r\n";
    assert(console_text(pod,860,raw,sizeof raw-1)==2);
    assert(!strncmp(raw,"story_coins 45000 ",18));
    assert(console_text(pod,860,raw,sizeof raw-1)==0);
    char flag[]="true_jedi // _TOUCHSCREEN\r\n";
    assert(console_text("levels/areas.txt",18682,flag,sizeof flag-1)==1);
    assert(!strncmp(flag,"//",2));
    assert(!console_text(pod,860,NULL,0));
}
