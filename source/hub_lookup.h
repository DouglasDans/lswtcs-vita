#pragma once
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

// UpdateCharacterLoad checks the collection for each unloaded actor. The
// IDs are immutable during this scan. Collection_Got still reads live
// ownership, and the game owns every scheduling and model load decision.
typedef struct {
    uintptr_t base;
    unsigned char **entries, **temp;
    const int *count, *level, *mode;
    int (*find)(int,void *,int);
    void (*update)(void);
} HubLookup;
typedef struct {
    unsigned char *entries;
    int count;
    uint8_t first[384]; // First matching record + 1, zero means absent.
} HubIndex;
static HubLookup hub_lookup;
static _Thread_local HubIndex *hub_scan;

static inline int hub_record_id(const unsigned char *record) {
    int16_t id;
    memcpy(&id,record,sizeof id);
    return id;
}

static inline int hub_find(uintptr_t site,int id,void *list,int length) {
    const HubLookup *h=&hub_lookup;
    if (site!=0x188848 || list || length || !hub_scan || (unsigned)id>=sizeof hub_scan->first ||
        *h->level || *h->mode) return h->find(id,list,length);
    HubIndex *scan=hub_scan;
    unsigned char *entries=*h->entries;
    int count=*h->count;
    if (!entries || count<1 || count>UINT8_MAX) return h->find(id,list,length);
    if (!scan->entries) {
        scan->entries=entries;
        scan->count=count;
        memset(scan->first,0,sizeof scan->first);
        for (int i=0;i<count;++i) {
            unsigned key=(unsigned)hub_record_id(entries+i*28);
            if (key<sizeof scan->first && !scan->first[key]) scan->first[key]=(uint8_t)(i+1);
        }
    }
    if (entries!=scan->entries || count!=scan->count) return h->find(id,list,length);
    int index=(int)scan->first[id]-1;
    unsigned char *record=index<0?NULL:entries+index*28;
    if (record && hub_record_id(record)!=id) return h->find(id,list,length);
    // InCollectList_Index publishes the record, even clearing it on a miss.
    *h->temp=record;
    return index;
}

static __attribute__((noinline)) int hub_collect_index(int id,void *list,int length) {
    return hub_find((uintptr_t)__builtin_return_address(0)-hub_lookup.base,id,list,length);
}

static __attribute__((noinline)) void hub_update_characters(void) {
    // Only Hub_Update. In particular, never cache during LoadAreaCharacters.
    HubIndex *outer=hub_scan;
    HubIndex local;
    local.entries=NULL;
    hub_scan=((uintptr_t)__builtin_return_address(0)==hub_lookup.base+0x223478 &&
              !outer && !*hub_lookup.level && !*hub_lookup.mode) ? &local : NULL;
    hub_lookup.update();
    hub_scan=outer;
}

static bool install_hub_lookup(so_module *module) {
    uintptr_t base=module->text_base;
    uintptr_t update=so_symbol(module,"_Z19UpdateCharacterLoadv");
    uintptr_t find=so_symbol(module,"_Z19InCollectList_IndexiP9COLLECTIDi");
    uintptr_t temp=so_symbol(module,"TempCollectID");
    uintptr_t level=so_symbol(module,"NewLData"),mode=so_symbol(module,"NewMode");
    if (!base || update!=base+0x188224 || find!=base+0x4e45cc ||
        temp!=base+0x83c7d8 || level!=base+0x811414 || mode!=base+0x6b8f10 ||
        *(const uint32_t *)(base+0x223474)!=0xebfcb716 ||
        *(const uint32_t *)(base+0x188844)!=0xebff176c ||
        *(const uint32_t *)(base+0x4e464c)!=0x358200 ||
        *(const uint32_t *)(base+0x4e4654)!=0x3581e8 ||
        *(const uint32_t *)(base+0x4e4618)!=0xe1d230f0 ||
        *(const uint32_t *)(base+0x4e4628)!=0xe282201c) return false;
    uintptr_t *a=hud_slot(module,update),*b=hud_slot(module,find);
    if ((uintptr_t)a!=base+0x63ff68 || (uintptr_t)b!=base+0x63f120) return false;
    hub_lookup=(HubLookup){base,(void *)(base+0x83c7ec),(void *)temp,
        (void *)(base+0x83c7f0),(void *)level,(void *)mode,(void *)find,(void *)update};
    *a=(uintptr_t)hub_update_characters;
    *b=(uintptr_t)hub_collect_index;
    return true;
}
