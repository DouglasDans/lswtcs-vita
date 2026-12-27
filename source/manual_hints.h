#pragma once
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

// Keep only the two lists of text IDs. Never share the live flags,
// callbacks, cooldowns or progress bytes with the manual browser.
typedef struct {
    uint16_t ids[2][54];
    unsigned count[2];
} ManualHints;

static inline bool manual_index(ManualHints *out,const unsigned char *table,size_t bytes) {
    if (!table || bytes!=55*36 || table[54*36]!=255 || table[54*36+1]!=255) return false;
    ManualHints next={0};
    for (unsigned i=0;i<54;++i) {
        uint16_t ids[2];
        memcpy(ids,table+i*36,sizeof ids);
        unsigned flags=table[i*36+4];
        if (!ids[0] || ids[0]>=1805 || (ids[1]!=UINT16_MAX && ids[1]>=1805)) return false;
        // MenuUpdateHints (0x29ede4, 0x29ed78), before direct_hints adds bit 8.
        if (!(flags&0x3c)) next.ids[0][next.count[0]++]=ids[0];
        if (!(flags&0x2c) && ids[1]!=UINT16_MAX && ids[1])
            next.ids[1][next.count[1]++]=ids[1];
    }
    if (!next.count[0] || !next.count[1]) return false;
    *out=next;
    return true;
}

// Formatting the mobile variants for physical controls makes some rows
// identical. Reuse shared console translations only inside the browser.
static inline uint16_t manual_topic(uint16_t id,char **strings,const uint16_t *shown,int count) {
    uint16_t previous,other;
    switch (id) {
        case 1501: previous=613; other=614; break;
        case 1502: previous=1500; other=614; break;
        case 1524: previous=602; other=642; break;
        case 1523: previous=1521; other=642; break;
        case 1565: previous=643; other=619; break;
        case 1577: previous=1543; other=655; break;
        default: return id;
    }
    const char *text=strings[other];
    if (!text || !*text || strchr(text,'[') || strchr(text,'%')) return id;
    for (int i=0;i<count;++i)
        if (!strcmp(strings[shown[i]],text)) return id;
    for (int i=0;i<count;++i)
        if (shown[i]==previous && !strcmp(strings[previous],strings[id])) return other;
    return id;
}

static inline int manual_items(const ManualHints *index,char **strings,int column,uint16_t ids[54]) {
    if (!strings || (unsigned)column>1) return 0;
    int count=0;
    for (unsigned i=0;i<index->count[column];++i) {
        uint16_t id=index->ids[column][i];
        if (strings[id] && *strings[id]) {
            ids[count]=manual_topic(id,strings,ids,count);
            ++count;
        }
    }
    return count;
}

static inline int manual_move(int cursor,int count,int up,int down) {
    if (count<=0) return 0;
    if (cursor>=count) cursor=count-1;
    if (cursor<0) cursor=0;
    if (up && !down && cursor>0) --cursor;
    if (down && !up && cursor+1<count) ++cursor;
    return cursor;
}
