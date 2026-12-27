#include <assert.h>
#include "../source/sound_profile.h"

int main(void) {
    unsigned char parser[0x580]={0};
    char *line=(char *)parser+0x108;
    char original[160];
    memset(original,'a',sizeof original);
    memcpy(original,"Sample name \"",13);
    strcpy(original+132," MaxVoicesBehaviour Replace");
    memcpy(line,original,sizeof original);
    uint32_t size=135264,cap=512;
    memcpy(parser+0x50c,&line,sizeof line);
    memcpy(parser+0x514,&cap,4);
    memcpy(parser+0x574,&size,4);
    strcpy((char *)parser+8,"Audio\\Audio.cfg");
    assert(!sound_profile(NULL,159));
    assert(!sound_profile(parser,-1));
    assert(!sound_profile(parser,512));
    assert(!sound_profile(parser,159));
    assert(!memcmp(original,line,sizeof original));
    assert(known_voice_rule(0x00000000u)==false);
    assert(!known_voice_rule(UINT32_MAX));
}
