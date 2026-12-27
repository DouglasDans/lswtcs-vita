#pragma once
#include "encounters.h"

// LoadSfx reads Audio.cfg via NuFParGetLine. Keep the native per-sample
// voice cap. Only these Android definitions force a playing voice to stop
// and restart at the cap. Both console configurations omit that override.
static inline bool known_voice_rule(uint32_t key) {
    static const uint32_t voices[]={
        0x0983a45du, 0x11f0cfa0u, 0x134cde3bu, 0x1771c855u, 0x19f12521u, 0x1fad208cu,
        0x2686d2c6u, 0x3917f924u, 0x3c46f0b1u, 0x40e15cd6u, 0x40f6c94au, 0x4338711du,
        0x471c16f8u, 0x4a563f7eu, 0x4c04cf8fu, 0x4e47cb68u, 0x4eb1f566u, 0x4fdf4c88u,
        0x511a0e01u, 0x517c2f7au, 0x5553676bu, 0x571325e5u, 0x5a7eab07u, 0x5b9beeceu,
        0x5f611896u, 0x604a289eu, 0x6866ce09u, 0x6b28a836u, 0x6e445a94u, 0x73fca328u,
        0x7e122620u, 0x82016ac5u, 0x8397bc4eu, 0x83f4f9afu, 0x90518d34u, 0x905d5f9fu,
        0x91bfed03u, 0x9d9dc14cu, 0xa94fbe79u, 0xabfa3f87u, 0xad0b09cdu, 0xae13e90bu,
        0xb0008b69u, 0xb0735becu, 0xc1bad94fu, 0xc468b77fu, 0xc4cdee8cu, 0xc5c7b1fau,
        0xc67a1639u, 0xc6a8eba5u, 0xc70c9764u, 0xcaf947e5u, 0xce48789fu, 0xd2809b95u,
        0xd47328a3u, 0xd5adceffu, 0xd68fb857u, 0xd89c0862u, 0xdf06fa40u, 0xdfbafa6du,
        0xdff5ac41u, 0xe481b757u, 0xe823430fu, 0xebc776e3u, 0xec107f9du, 0xee86b755u,
        0xef5a60c7u, 0xf4ed6bc5u, 0xfed890efu,
    };
    size_t first=0,last=sizeof voices/sizeof voices[0];
    while (first<last) {
        size_t mid=first+(last-first)/2;
        if (voices[mid]==key) return true;
        if (voices[mid]<key) first=mid+1;
        else last=mid;
    }
    return false;
}

static inline bool sound_profile(unsigned char *parser,int n) {
    if (!parser || n<119 || n>184 || parser[0x578] || pack_word(parser+0x574)!=135264 ||
        pack_word(parser+0x514)!=512) return false;
    char *line;
    memcpy(&line,parser+0x50c,sizeof line);
    if (line!=(char *)parser+0x108 || line[n] || memcmp(line,"Sample name \"",13) ||
        !scene_path((const char *)parser+8,"audio/audio.cfg")) return false;

    uint32_t key=script_signature(line,(unsigned)n);
    static const char replace[]=" MaxVoicesBehaviour Replace";
    char *end=line+n-(sizeof replace-1);
    if (!memcmp(end,replace,sizeof replace-1) && known_voice_rule(key)) {
        memset(end,' ',sizeof replace-1);
        return true;
    }
    // Factory steam vent. Change only this loop's gain, not the master bus.
    if (n==135 && key==0xe39f4aecu && !memcmp(line+88,"volume 1000",11)) {
        line[95]='4';
        return true;
    }
    return false;
}
