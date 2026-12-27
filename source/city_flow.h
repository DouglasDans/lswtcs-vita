#pragma once
#include <stdbool.h>
#include <string.h>

// Map retained Android box IDs 198..277 to the original 178..257.
// Only rewrite numeric link fields, never names, coordinates or script text.
static inline unsigned city_relink(char *text,unsigned size) {
    unsigned count=0;
    char *end=text+size;
    for (char *s=text;s<end;) {
        char *next=memchr(s,'\n',end-s);
        if (!next) next=end;
        while (s<next && (*s==' ' || *s=='\t')) ++s;
        if (next-s>=10 && (!memcmp(s,"BoxID ",6) || !memcmp(s,"Child ",6) ||
                            !memcmp(s,"Parent ",7))) {
            char *field=s+(*s=='P'?7:6);
            if (next-field>=4 && (field[3]==' ' || field[3]=='\r') &&
                field[0]>='1' && field[0]<='2' && field[1]>='0' && field[1]<='9' &&
                field[2]>='0' && field[2]<='9') {
                int id=(field[0]-'0')*100+(field[1]-'0')*10+field[2]-'0';
                if (id>=198 && id<=277) {
                    id-=20;
                    field[0]='0'+id/100;
                    field[1]='0'+id/10%10;
                    ++count;
                }
            }
        }
        if (next==end) break;
        s=next+1;
    }
    return count;
}

// The v2.0.2.02 file extends past the 16-bit ScriptEdit offset range.
// Remove the four OutputOnly flags and the mobile chain which gates each
// letter on its predecessor. Retain the original per-letter Force actions.
static inline bool city_flow(char *out,unsigned capacity,const char *src,unsigned n) {
    static const struct { unsigned start,end; } keep[]={
        {0,7713},{8210,38797},{38811,39161},{39175,39690},
        {39704,40053},{40067,41363},{45198,66188}
    };
    if (!out || !src || n!=66735 || capacity!=61800) return false;
    unsigned used=0;
    for (unsigned i=0;i<sizeof keep/sizeof keep[0];i++) {
        unsigned length=keep[i].end-keep[i].start;
        if (keep[i].end>n || length>capacity-used) return false;
        memcpy(out+used,src+keep[i].start,length);
        used+=length;
    }
    return used==capacity && city_relink(out,used)==287;
}
