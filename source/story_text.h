#pragma once
#include <stdint.h>
#include <string.h>
#include <strings.h>

// Shared PS3 / Xbox 360 wording for story, chapters, results and collectibles.
// Positions and lengths are UTF-8 bytes in the original Android 2.0.2.02 row.
// Keep the original arena intact and give every replacement its own storage.
static inline unsigned story_text(const char *path, char **table, int count) {
    if (!path || !table || count!=1805) return 0;
    const char *file=path;
    for (const char *p=path; *p; ++p)
        if (*p=='/' || *p=='\\') file=p+1;

    typedef struct { uint16_t start, remove; const char *insert; } Edit;
    typedef struct {
        const char *file;
        uint16_t id;
        uint32_t hash;
        uint16_t before, after, offset;
        Edit edits[4];
    } Row;
    static const Row rows[] = {
        {"french.txt",57,0xf740f072u,20,20,0,{{12,1,"h"}}},
        {"french.txt",66,0x8bf6085du,14,14,21,{{6,1,"h"}}},
        {"french.txt",71,0xbfb71a75u,26,26,36,{{6,1,"h"}}},
        {"french.txt",74,0x54866c55u,24,24,63,{{6,1,"h"}}},
        {"french.txt",78,0xbf4f0b4bu,16,16,88,{{8,1,"h"}}},
        {"french.txt",266,0xa3df0becu,24,24,105,{{12,1,"j"}}},
        {"french.txt",267,0xa7020015u,24,24,130,{{12,1,"j"}}},
        {"french.txt",438,0x7c8e0283u,151,153,155,{{92,0,"nt"}}},
        {"french.txt",486,0x70c6f943u,207,210,309,{{160,0,"fait "},{164,3,""},{168,0,"r"}}},
        {"french.txt",561,0x4b643cafu,17,18,520,{{14,1,"Ô"}}},
        {"french.txt",566,0x3956beb1u,32,33,539,{{10,1,"Ê"}}},
        {"french.txt",831,0xb5f29ebfu,18,18,573,{{10,1,"h"}}},
        {"italian.txt",1631,0x03519e17u,176,174,592,{{110,1,""},{133,1,""},{135,1,"o"}}},
        {"italian.txt",1635,0x1e2488aau,175,174,767,{{110,1,""}}},
        {"italian.txt",1639,0x03519e17u,176,174,942,{{110,1,""},{133,1,""},{135,1,"o"}}},
        {"italian.txt",1643,0x1e2488aau,175,174,1117,{{110,1,""}}},
        {"italian.txt",1647,0x03519e17u,176,174,1292,{{110,1,""},{133,1,""},{135,1,"o"}}},
        {"italian.txt",1651,0x1e2488aau,175,174,1467,{{110,1,""}}},
        {"italian.txt",1664,0x8f7ee1a0u,18,21,1642,{{6,2,"guida"},{9,0,"a v"},{10,0,"ico"},{11,7,"o"}}},
        {"german.txt",130,0x400c0a02u,18,16,1664,{{15,1,""},{17,1,""}}},
        {"german.txt",132,0x55cae4e3u,12,10,1681,{{9,1,""},{11,1,""}}},
        {"german.txt",133,0x6ba2e209u,13,11,1692,{{10,1,""},{12,1,""}}},
        {"german.txt",418,0x5b84b3cbu,201,223,1704,{{78,1,"o"},{82,0,"n ist"},{131,1,"ihr"},{174,0,"kreuz und quer "}}},
        {"german.txt",419,0xc8559f2du,219,231,1928,{{190,0,"abgelegenen "}}},
        {"german.txt",420,0x19b640eeu,177,204,2160,{{4,0," der teuflische"},{19,0,"nur "},{21,0,"n de"},{122,0,"bis "}}},
        {"german.txt",697,0xf66d09dbu,68,69,2365,{{33,3,"riff"}}},
        {"danish.txt",300,0x2fd623feu,6,6,2435,{{0,1,"Bo"},{2,4,"nty"}}},
        {"danish.txt",331,0x0c8b805au,9,10,2442,{{4,0," "}}},
        {"danish.txt",332,0x2cd3ee8du,11,12,2453,{{4,0," "}}},
        {"danish.txt",345,0x17b03ae4u,22,23,2466,{{0,1,"Bo"},{2,8,"nty Hunt"}}},
        {"danish.txt",346,0x76b67c5fu,13,13,2490,{{8,1," "}}},
        {"danish.txt",638,0x0824de89u,89,89,2504,{{27,1," "}}},
        {"danish.txt",852,0xe632e431u,13,12,2594,{{9,1,""}}},
        {"spanish.txt",130,0x45e313abu,29,29,2607,{{23,1,"m"}}},
        {"spanish.txt",312,0x718d113cu,187,187,2637,{{151,1,"m"}}},
        {"spanish.txt",331,0x53561addu,15,12,2825,{{0,1,"Piez"},{2,6,""}}},
        {"spanish.txt",332,0x69770c56u,16,13,2838,{{0,1,"Piez"},{2,6,""}}},
        {"spanish.txt",336,0x06e5d71du,10,9,2852,{{8,1,""}}},
        {"spanish.txt",342,0xc1865dd7u,22,23,2862,{{12,0,"s"}}},
        {"spanish.txt",399,0xfd356594u,17,16,2886,{{0,0,"Zam's "},{10,7,""}}},
        {"spanish.txt",427,0x142f0668u,199,199,2903,{{68,1,"r"}}},
        {"spanish.txt",448,0x01195bb0u,136,136,3103,{{17,1,"e"}}},
        {"spanish.txt",458,0xaad37626u,127,127,3240,{{60,1,"j"}}},
        {"spanish.txt",463,0xd566aa19u,176,176,3368,{{35,1,"j"}}},
        {"spanish.txt",472,0xe9393ea2u,134,134,3545,{{97,1,"j"}}},
        {"spanish.txt",482,0x430d6185u,258,258,3680,{{147,1,"j"}}},
        {"spanish.txt",485,0x7cf84ba0u,210,210,3939,{{120,1,"j"}}},
        {"spanish.txt",486,0x716f06f9u,172,173,4150,{{11,1,"j"},{60,1,"w"},{67,0,"s"},{82,1,"s"}}},
        {"spanish.txt",487,0xec94bb9cu,155,155,4324,{{84,1,"j"},{150,1,"j"}}},
        {"spanish.txt",488,0xf9414d61u,189,189,4480,{{114,1,"j"}}},
        {"spanish.txt",546,0x5e51fc10u,36,39,4670,{{0,2,"BA"},{3,1,""},{5,3,"LLA"},{14,0," 2ª"}}},
        {"spanish.txt",571,0x69c75d8du,29,29,4710,{{17,1," "}}},
        {"spanish.txt",622,0xac73a06du,168,167,4740,{{97,2,"U"}}},
        {"spanish.txt",634,0x72fa4781u,118,115,4908,{{29,3,""}}},
        {"spanish.txt",671,0x3ff1b8a4u,5,4,5024,{{0,5,"Caca"}}},
        {"spanish.txt",678,0x94c3ef93u,36,36,5029,{{30,1,"m"}}},
        {"spanish.txt",689,0x5ce3ff5fu,19,19,5066,{{15,1,"e"}}},
        {"spanish.txt",697,0xc4a5cae5u,74,76,5086,{{66,0,"an"}}},
        {"spanish.txt",699,0x259e2d45u,10,9,5163,{{5,1,""}}},
        {"spanish.txt",833,0xe4bb0022u,3,5,5173,{{0,2,"Juga"}}},
        {"spanish.txt",1323,0xca156003u,21,21,5179,{{15,1,"m"}}},
        {"spanish.txt",1335,0x20bc50a8u,4,4,5201,{{0,1,"b"}}},
        {"spanish.txt",1421,0x2989f480u,16,16,5206,{{4,1," "}}},
        {"spanish.txt",1434,0x4a10de1du,10,9,5223,{{8,1,""}}},
        {"spanish.txt",1600,0x91f9ad48u,130,131,5233,{{11,0,"g"}}},
        {"spanish.txt",1601,0x42672322u,96,96,5365,{{44,1," "}}},
        {"spanish.txt",1605,0x8f04ec4du,129,129,5462,{{44,1," "}}},
        {"spanish.txt",1608,0x202373e4u,121,121,5592,{{21,1," "}}},
        {"spanish.txt",1611,0x77f59292u,164,164,5714,{{44,1," "}}},
        {"spanish.txt",1614,0x89e7a76au,161,161,5879,{{44,1," "}}},
        {"spanish.txt",1617,0x77d90c87u,173,173,6041,{{44,1," "}}},
        {"spanish.txt",1620,0xecd76388u,184,184,6215,{{44,1," "}}},
        {"spanish.txt",1626,0xa61031f3u,150,150,6400,{{44,1," "}}},
        {"spanish.txt",1628,0x8a5c1c26u,97,97,6551,{{44,1," "}}},
        {"spanish.txt",1652,0xb430ccbeu,138,138,6649,{{31,1,"w"}}},
        {"spanish.txt",1670,0xdfb62029u,15,17,6788,{{1,1,"ú"},{5,0," "}}},
    };
    static char translated[6806];
    unsigned changed=0;
    for (unsigned i=0; i<sizeof rows/sizeof rows[0]; ++i) {
        const Row *row=&rows[i];
        if (strcasecmp(file,row->file) || row->id>=count ||
            row->offset+row->after>=sizeof translated) continue;
        const char *src=table[row->id];
        if (!src || strlen(src)!=row->before) continue;
        uint32_t hash=2166136261u;
        for (unsigned j=0; j<row->before; ++j)
            hash=(hash^(unsigned char)src[j])*16777619u;
        if (hash!=row->hash) continue;
        char *dst=translated+row->offset;
        size_t from=0, used=0;
        for (unsigned j=0; j<4 && row->edits[j].insert; ++j) {
            const Edit *e=&row->edits[j];
            size_t n=strlen(e->insert);
            if (e->start<from || e->start+e->remove>row->before ||
                used+e->start-from+n>row->after) return changed;
            memcpy(dst+used,src+from,e->start-from);
            used+=e->start-from;
            memcpy(dst+used,e->insert,n);
            used+=n;
            from=e->start+e->remove;
        }
        if (used+row->before-from!=row->after) continue;
        memcpy(dst+used,src+from,row->before-from+1);
        table[row->id]=dst;
        ++changed;
    }
    return changed;
}
