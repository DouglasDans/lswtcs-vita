#pragma once
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

// Text_LanguageList uses IDs, not ordinal positions. The last two entries
// in this edition are Spanish (3) and Danish (8).
typedef struct { int id; const char *name; } LanguageEntry;
static inline bool supported_language(int id) {
    return (id>=1 && id<=5) || id==8;
}

static inline int language_preference(const char *bytes,int size) {
    if (size!=2 || bytes[1]!='\n') return 0;
    int id=bytes[0]-'0';
    return supported_language(id)?id:0;
}

static inline int startup_language(const LanguageEntry *list,int count,
                                    int device,int saved,bool select) {
    if (!list || count!=6) return device;
    unsigned seen=0;
    for (int i=0;i<count;i++) {
        int id=list[i].id;
        if (!supported_language(id) || !list[i].name || (seen&(1u<<id))) return device;
        seen|=1u<<id;
    }
    // An unsupported ID invokes the original language menu in LoadPerm.
    if (select) return -1;
    if (supported_language(saved)) return saved;
    return supported_language(device)?device:1;
}
