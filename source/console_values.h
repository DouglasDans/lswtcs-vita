#pragma once
#include "scene_profile.h"

// Confirmed differences shared by both console editions. Empty replacements
// remove a mobile override and retain the engine default. A matching file
// size and current directive are required. Keep unrelated fields untouched.
typedef struct { const char *before, *after; } ConsoleValue;
typedef struct { unsigned bytes; const char *path; ConsoleValue values[6]; } ConsoleFile;
static const ConsoleFile console_files[] = {
    {913, "chars/bantha/bantha.txt", {
        {"hit_points=4", "hit_points=2"},
    }},
    {1913, "chars/bodyguard/bodyguard.txt", {
        {"hit_points=3", "hit_points=5"},
    }},
    {965, "chars/dewback/dewback.txt", {
        {"hit_points=4", "hit_points=2"},
    }},
    {3386, "chars/gamorreanguard/gamorreanguard.txt", {
        {"hit_points=1", "hit_points=2"},
    }},
    {5928, "chars/imperialguard/imperialguard.txt", {
        {"hit_points=2", "hit_points=5"},
    }},
    {565, "chars/snowmob/snowmob.txt", {
        {"hit_points=4", "hit_points=2"},
    }},
    {956, "chars/tauntaun/tauntaun.txt", {
        {"hit_points=4", "hit_points=2"},
    }},
    {509, "chars/tractor/tractor.txt", {
        {"hit_points=4", "hit_points=2"},
    }},
    {503, "levels/bonus_gunship/bonus_gunship.txt", {
        {"story_coins 13000", "story_coins 50000"},
        {"freeplay_coins 13000", "freeplay_coins 100000"},
    }},
    {15364, "levels/bonus_gunship/bonus_gunship_a/bonus_gunship_a.txt", {
        {"blobshadow_fadenear 60", "blobshadow_fadenear 5"},
        {"blobshadow_fadefar 100", "blobshadow_fadefar 10"},
    }},
    {10881, "levels/bonus_gunship/bonus_gunship_b/bonus_gunship_b.txt", {
        {"blobshadow_fadenear 60", "blobshadow_fadenear 5"},
        {"blobshadow_fadefar 100", "blobshadow_fadefar 10"},
    }},
    {13879, "levels/episode_i/gungan/gungan_a/gungan_a.txt", {
        {"farclip=40", "farclip=50"},
        {"lowendparticlethin 10", ""},
    }},
    {3926, "levels/episode_i/gungan/gungan_e/gungan_e.txt", {
        {"lowendparticlethin 10", ""},
    }},
    {8710, "levels/episode_i/maul/maul_a/maul_a.txt", {
        {"backr=49", "backr=0"},
        {"backg=63", "backg=0"},
        {"backb=81", "backb=0"},
        {"lowendfarclip=10", ""},
        {"lowendfogstart=6", ""},
    }},
    {6817, "levels/episode_i/maul/maul_e/maul_e.txt", {
        {"backr=138", "backr=0"},
        {"backg=102", "backg=99"},
        {"backb=224", "backb=150"},
        {"lowendfarclip 10", ""},
        {"lowendfogstart 7", ""},
        {"lowendparticlethin 10", ""},
    }},
    {27041, "levels/episode_i/negotiations/negotiations_a/negotiations_a.txt", {
        {"lowendparticlethin 10", ""},
    }},
    {5337, "levels/episode_i/negotiations/negotiations_b/negotiations_b.txt", {
        {"lowendparticlethin 10", ""},
    }},
    {10104, "levels/episode_i/negotiations/negotiations_c/negotiations_c.txt", {
        {"lowendparticlethin 10", ""},
    }},
    {860, "levels/episode_i/podrace/podrace.txt", {
        {"story_coins 2000", "story_coins 45000"},
        {"freeplay_coins 2000", "freeplay_coins 45000"},
    }},
    {25508, "levels/episode_i/podsprint/podsprint_a/podsprint_a.txt", {
        {"lowendparticlethin 10", ""},
    }},
    {30104, "levels/episode_i/retakepalace/retake_b/retake_b.txt", {
        {"lowendparticlethin 10", ""},
    }},
    {20758, "levels/episode_i/retakepalace/retake_d/retake_d.txt", {
        {"lowendfogstart 12", ""},
        {"lowendfarclip 16", ""},
    }},
    {8832, "levels/episode_ii/factory/factory_g/factory_g.txt", {
        {"lowendparticlethin 10", ""},
    }},
    {595, "levels/episode_ii/gunship/gunship.txt", {
        {"story_coins 20000", "story_coins 30000"},
        {"freeplay_coins 30000", "freeplay_coins 40000"},
    }},
    {15528, "levels/episode_ii/gunship/gunship_a/gunship_a.txt", {
        {"blobshadow_fadenear 60", "blobshadow_fadenear 5"},
        {"blobshadow_fadefar 100", "blobshadow_fadefar 10"},
        {"lowendparticlethin 10", ""},
    }},
    {10925, "levels/episode_ii/gunship/gunship_b/gunship_b.txt", {
        {"blobshadow_fadenear 60", "blobshadow_fadenear 5"},
        {"blobshadow_fadefar 100", "blobshadow_fadefar 10"},
        {"lowendparticlethin 10", ""},
    }},
    {21319, "levels/episode_ii/kamino/kamino_e/kamino_e.txt", {
        {"lowendfogstart 13", ""},
        {"lowendfarclip 17", ""},
        {"lowendparticlethin 10", ""},
    }},
    {9355, "levels/episode_ii/kamino/kamino_f/kamino_f.txt", {
        {"lowendparticlethin 10", ""},
    }},
    {3235, "levels/episode_ii/pursuit/pursuit_a/pursuit_a.txt", {
        {"specialminikit at_gizmo \"spin_a11\" pickup \"MINTIE\"", ""},
        {"lowendparticlethin 10", ""},
    }},
    {1440, "levels/episode_ii/pursuit/pursuit_b/pursuit_b.txt", {
        {"lowendparticlethin 10", ""},
    }},
    {5552, "levels/episode_ii/pursuit/pursuit_c/pursuit_c.txt", {
        {"specialminikit at_gizmo \"spin_a31\" pickup \"TIEMIN\"", ""},
        {"lowendparticlethin 10", ""},
    }},
    {1509, "levels/episode_ii/pursuit/pursuit_d/pursuit_d.txt", {
        {"lowendparticlethin 10", ""},
    }},
    {3177, "levels/episode_ii/pursuit/pursuit_e/pursuit_e.txt", {
        {"lowendparticlethin 10", ""},
    }},
    {8635, "levels/episode_iii/cruiser/cruiser_a/cruiser_a.txt", {
        {"nearclip 0.1", "nearclip 0.021"},
    }},
    {7481, "levels/episode_iii/cruiser/cruiser_b/cruiser_b.txt", {
        {"lowendparticlethin 10", ""},
    }},
    {403, "levels/episode_iii/dogfight/dogfight.txt", {
        {"story_coins 70000", "story_coins 75000"},
        {"freeplay_coins 70000", "freeplay_coins 75000"},
    }},
    {10613, "levels/episode_iii/dogfight/dogfight_a/dogfight_a.txt", {
        {"lowendparticlethin=10.0f", ""},
    }},
    {784, "levels/episode_iii/kashyyyk/kashyyyk.txt", {
        {"story_coins 45000", "story_coins 65000"},
        {"freeplay_coins 65000", "freeplay_coins 90000"},
    }},
    {406, "levels/episode_iii/temple/temple.txt", {
        {"story_coins 20000", "story_coins 35000"},
        {"freeplay_coins 50000", "freeplay_coins 75000"},
    }},
    {13823, "levels/episode_iii/temple/temple_c/temple_c.txt", {
        {"lowendfarclip 12", ""},
        {"lowendfogstart 8", ""},
    }},
    {24773, "levels/episode_iii/vader/vader_a/vader_a.txt", {
        {"lowendparticlethin 10", ""},
    }},
    {11938, "levels/episode_iii/vader/vader_c/vader_c.txt", {
        {"lowendparticlethin 10.0f", ""},
    }},
    {29814, "levels/episode_iv/deathstarbattle/deathstarbattle_a/deathstarbattle_a.txt", {
        {"lowendparticlethin 10", ""},
    }},
    {48012, "levels/episode_iv/deathstarbattle/deathstarbattle_b/deathstarbattle_b.txt", {
        {"lowendparticlethin 10", ""},
    }},
    {53070, "levels/episode_iv/deathstarbattle/deathstarbattle_c/deathstarbattle_c.txt", {
        {"lowendparticlethin 10", ""},
    }},
    {48723, "levels/episode_iv/deathstarbattle/deathstarbattle_d/deathstarbattle_d.txt", {
        {"lowendparticlethin 10", ""},
        {"nearclip_360 0.9", "nearclip_360 0.18"},
        {"nearclip_pc 0.9", "nearclip_pc 0.18"},
    }},
    {12961, "levels/episode_iv/deathstarrescue/deathstarrescue_a/deathstarrescue_a.txt", {
        {"lowendparticlethin 10", ""},
    }},
    {25832, "levels/episode_iv/deathstarrescue/deathstarrescue_b/deathstarrescue_b.txt", {
        {"backr 255", "backr 0"},
        {"backg 255", "backg 0"},
        {"backb 255", "backb 0"},
        {"lowendfarclip 12", ""},
        {"lowendfogstart 8", ""},
        {"lowendparticlethin 10", ""},
    }},
    {2621, "levels/episode_iv/deathstarrescue/deathstarrescue_e/deathstarrescue_e.txt", {
        {"lowendparticlethin 10", ""},
    }},
    {35905, "levels/episode_iv/moseisley/moseisley_a/moseisley_a.txt", {
        {"lowendparticlethin 10", ""},
    }},
    {418, "levels/episode_iv/moseisley/moseisley_intro/moseisley_intro.txt", {
        {"lowendparticlethin 10", ""},
    }},
    {45626, "levels/episode_iv/tatooine/tatooine_b/tatooine_b.txt", {
        {"lowendparticlethin 10", ""},
    }},
    {14178, "levels/episode_v/asteroidchase/asteroidchase_a/asteroidchase_a.txt", {
        {"lowendparticlethin 10", ""},
    }},
    {23696, "levels/episode_v/asteroidchase/asteroidchase_b/asteroidchase_b.txt", {
        {"lowendparticlethin 10", ""},
    }},
    {11172, "levels/episode_v/asteroidchase/asteroidchase_c/asteroidchase_c.txt", {
        {"lowendparticlethin 10", ""},
    }},
    {20116, "levels/episode_v/asteroidchase/asteroidchase_d/asteroidchase_d.txt", {
        {"lowendparticlethin 10", ""},
    }},
    {18789, "levels/episode_v/hothbattle/hothbattle_a/hothbattle_a.txt", {
        {"pspcharclip 50.0", "pspcharclip 65.0"},
        {"lowendparticlethin 10", ""},
        {"lowendfarclip 60", ""},
        {"lowendfogstart 40", ""},
    }},
    {9807, "levels/episode_v/hothbattle/hothbattle_b/hothbattle_b.txt", {
        {"lowendparticlethin 10", ""},
    }},
    {22262, "levels/episode_v/hothbattle/hothbattle_c/hothbattle_c.txt", {
        {"lowendparticlethin 10", ""},
        {"lowendfarclip 60", ""},
        {"lowendfogstart 40", ""},
    }},
    {16629, "levels/episode_v/hothbattle/hothbattle_d/hothbattle_d.txt", {
        {"lowendparticlethin 10", ""},
    }},
    {13564, "levels/episode_v/hothbattle/hothbattle_e/hothbattle_e.txt", {
        {"lowendparticlethin 10", ""},
    }},
    {25187, "levels/episode_v/hothescape/hothescape_a/hothescape_a.txt", {
        {"lowendparticlethin 10", ""},
    }},
    {21100, "levels/episode_vi/deathstar2battle/deathstar2battle_b/deathstar2battle_b.txt", {
        {"lowendparticlethin 10", ""},
    }},
    {14945, "levels/episode_vi/deathstar2battle/deathstar2battle_c/deathstar2battle_c.txt", {
        {"lowendparticlethin 10", ""},
    }},
    {754, "levels/episode_vi/emperorfight/emperorfight.txt", {
        {"story_coins 25000", "story_coins 35000"},
        {"freeplay_coins 65000", "freeplay_coins 80000"},
    }},
    {37645, "levels/episode_vi/endorbattle/endorbattle_b/endorbattle_b.txt", {
        {"lowendparticlethin 10", ""},
    }},
    {21815, "levels/episode_vi/endorbattle/endorbattle_c/endorbattle_c.txt", {
        {"lowendparticlethin 10", ""},
    }},
    {38047, "levels/episode_vi/jabbaspalace/jabbaspalace_b/jabbaspalace_b.txt", {
        {"lowendparticlethin 10", ""},
    }},
    {125, "levels/episode_vi/jabbaspalace/jabbaspalace_intro/jabbaspalace_intro1.txt", {
        {"lowendparticlethin 10", ""},
    }},
    {282, "levels/episode_vi/jabbaspalace/jabbaspalace_intro/jabbaspalace_intro2.txt", {
        {"lowendparticlethin 10", ""},
    }},
    {36840, "levels/episode_vi/sarlaccpit/sarlaccpit_a/sarlaccpit_a.txt", {
        {"lowendparticlethin 10", ""},
    }},
    {584, "levels/episode_vi/speederchase/speederchase.txt", {
        {"story_coins 30000", "story_coins 55000"},
        {"freeplay_coins 40000", "freeplay_coins 70000"},
    }},
};

static inline const ConsoleFile *value_profile(const char *path, unsigned bytes) {
    for (size_t i=0; i<sizeof console_files / sizeof console_files[0]; ++i) {
        const ConsoleFile *f = &console_files[i];
        if (bytes == f->bytes && scene_path(path, f->path)) return f;
    }
    return NULL;
}

static inline size_t replace_value(const ConsoleFile *file, char *line, size_t n, size_t space) {
    if (!line || !n || n > space || !strchr("hsfbnpl",line[0])) return 0;
    if (!file) return 0;
    for (unsigned i=0; i<sizeof file->values/sizeof file->values[0] && file->values[i].before; ++i) {
        ConsoleValue v = file->values[i];
        size_t was=strlen(v.before), now=strlen(v.after);
        if (n < was || space < now || memcmp(line,v.before,was)) continue;
        if (was < n && (line[was]!=' ' || was+2 >= n || memcmp(line+was+1,"//",2))) continue;
        memcpy(line,v.after,now);
        if (n>now) memset(line+now,' ',n-now);
        if (space>now && space>n) line[now>n?now:n]=0;
        return now>n?now:n;
    }
    return 0;
}

static inline size_t value_line(const char *path, unsigned bytes, char *line, size_t n, size_t space) {
    return replace_value(value_profile(path,bytes),line,n,space);
}

// Keep the second door one-way in both shipped text layouts. Recover the
// six bytes for the directive from CRLF endings or indentation in this block.
static inline bool beach_door(char *text,size_t size) {
    static const char compact[]="door_start\r\nspline=\"door_from_beach\"\r\nlevel=\"kashyyyk_a\"\r\n"
                                "door_end\r\ndoor_start\r\nspline=\"door_to_swamp\"\r\n";
    static const char restored[]="door_start\nspline=\"door_from_beach\"\nlevel=\"kashyyyk_a\"\n"
                                 "1_way\ndoor_end\ndoor_start\nspline=\"door_to_swamp\"\n";
    static const char full[]="door_start\r\n\tspline=\"door_from_beach\"\r\n\tlevel=\"kashyyyk_a\"\r\ndoor_end\r\n\r\n";
    static const char other[]="door_start\nspline=\"door_from_beach\"\nlevel=\"kashyyyk_a\"\n1_way\ndoor_end\n\r\n";
    _Static_assert(sizeof compact==sizeof restored && sizeof full==sizeof other,"door sizes");
    if (size==16553 && !memcmp(text+3159,compact,sizeof compact-1)) {
        memcpy(text+3159,restored,sizeof restored-1);
        return true;
    }
    if (size==18198 && !memcmp(text+3373,full,sizeof full-1)) {
        memcpy(text+3373,other,sizeof other-1);
        return true;
    }
    return false;
}

static inline bool camera_profile(const char *path,unsigned size) {
    if (size==40440 && scene_path(path,"levels/map/map/map.txt")) return true;
    if (size==32709 && scene_path(path,"levels/episode_vi/emperorfight/emperorfight_a/emperorfight_a.txt")) return true;
    for (size_t i=0;i<sizeof zoom_scenes/sizeof zoom_scenes[0];++i)
        if (size==zoom_scenes[i].size && scene_path(path,zoom_scenes[i].file)) return true;
    return false;
}

// Apply only to the temporary text read by the engine. Never resize a pack.
static inline unsigned console_text(const char *path,unsigned bytes,char *data,size_t size) {
    if (!data || !size) return 0;
    if (size==bytes && (size==16553 || size==18198) &&
        scene_path(path,"levels/episode_iii/kashyyyk/kashyyyk_b/kashyyyk_b.txt"))
        return beach_door(data,size);
    const ConsoleFile *profile=value_profile(path,bytes);
    bool camera=camera_profile(path,bytes);
    bool areas = bytes == 18682 && scene_path(path,"levels/areas.txt");
    bool cruiser = bytes == 8635 &&
        scene_path(path,"levels/episode_iii/cruiser/cruiser_a/cruiser_a.txt");
    // Two LF endings leave room for the longer near plane without moving
    // any following packed data. The engine reads LF or CRLF.
    static const char old_clip[] = "nearclip 0.1\r\nfognear 1\r\n";
    static const char new_clip[] = "nearclip 0.021\nfognear 1\n";
    _Static_assert(sizeof old_clip == sizeof new_clip,"clip block size");
    unsigned count=0;
    // Only settings block 1 uses this fog. Preserve the second black set.
    if (bytes==6817 && size==bytes && scene_path(path,"levels/episode_i/maul/maul_e/maul_e.txt")) {
        static const char black[]="fogr=0\r\nfogg=0\r\nfogb=0\r\n";
        static const char color[]="fogr=49\nfogg=63\nfogb=81\n";
        _Static_assert(sizeof black==sizeof color,"fog size");
        if (!memcmp(data+5730,black,sizeof black-1)) {
            memcpy(data+5730,color,sizeof color-1);
            count+=3;
        }
    }
    char *end=data+size;
    for (char *s=data;s<end;) {
        if (cruiser && (size_t)(end-s) >= sizeof old_clip-1 &&
            !memcmp(s,old_clip,sizeof old_clip-1)) {
            memcpy(s,new_clip,sizeof new_clip-1);
            s += sizeof new_clip-1;
            ++count;
            continue;
        }
        char *stop=memchr(s,'\n',(size_t)(end-s));
        if (!stop) stop=end;
        size_t len=(size_t)(stop-s);
        if (len && s[len-1]=='\r') --len;
        if (camera && len && len<512 && (*s=='c' || *s=='l' || *s=='o')) {
            char line[512];
            memcpy(line,s,len);
            line[len]=0;
            if (omit_camera_line(path,bytes,line,(int)len)) {
                memset(s,' ',len);
                ++count;
            } else if (scene_line(path,bytes,line,(int)len)) {
                memcpy(s,line,len);
                ++count;
            }
        }
        if (areas && len==sizeof("true_jedi // _TOUCHSCREEN")-1 &&
            !memcmp(s,"true_jedi // _TOUCHSCREEN",len)) {
            s[0]='/'; s[1]='/'; ++count;
        } else {
            // The two Death Star near planes need one more decimal place.
            // Consume the CR, preserving LF and every subsequent byte offset.
            bool extra=bytes==48723 && stop<end && stop>s+len && *s=='n';
            if (replace_value(profile,s,len,len+extra)) ++count;
        }
        if (stop==end) break;
        s=stop+1;
    }
    return count;
}

static inline int value_parser_line(unsigned char *parser,int n) {
    if (!parser || n<8 || n>50 || parser[0x578]) return n;
    char *s;
    uint32_t cap,bytes;
    memcpy(&s,parser+0x50c,sizeof s);
    memcpy(&cap,parser+0x514,4);
    memcpy(&bytes,parser+0x574,4);
    if (cap!=512 || s!=(char *)parser+0x108 || s[n] || !strchr("hsfbnplt",s[0])) return n;
    const char *path=(char *)parser+8;
    if (!memchr(path,0,256)) return n;
    if (bytes==18682 && scene_path(path,"levels/areas.txt") &&
        (!strcmp(s,"true_jedi") || !strcmp(s,"true_jedi // _TOUCHSCREEN"))) return -2;
    size_t changed=value_line(path,bytes,s,n,cap-1);
    return changed ? (int)changed : n;
}

static inline uint32_t pack_word(const unsigned char *p) {
    uint32_t v;
    memcpy(&v,p,sizeof v);
    return v;
}

// Scope the packed path to the known levelstxt.pak table. Apply changes only
// to a returned, bounds-checked buffer. Ignore all other packs and languages.
static inline unsigned console_level_entry(unsigned char *pack, unsigned item,
                                           char *data, unsigned size) {
    enum { TOTAL = 3164701, ENTRIES = 404, PACK_DIRECTORY_END = 24 + ENTRIES*28 };
    if (pack && data && item==807 && size==18198 && pack_word(pack)==0x1234567a &&
        pack_word(pack+4)==1152 && pack_word(pack+8)==5075074) {
        const unsigned char *item_data=pack+24+806*28;
        if (pack_word(item_data+4)==1976149 && pack_word(item_data+8)==size &&
            data==(char*)pack+1976149) return beach_door(data,size);
    }
    if (!pack || !data || !item || item>ENTRIES || !size ||
        pack_word(pack)!=0x1234567a || pack_word(pack+4)!=ENTRIES ||
        pack_word(pack+8)!=TOTAL) return 0;
    const unsigned char *entry = pack+24+(item-1)*28;
    unsigned name=pack_word(entry), off=pack_word(entry+4);
    if (name<PACK_DIRECTORY_END || name>=off || off>=TOTAL || size>TOTAL-off ||
        pack_word(entry+8)!=size || data!=(char *)pack+off) return 0;
    const char *file=(const char *)pack+name;
    const char *end=memchr(file,0,off-name < 240 ? off-name : 240);
    if (!end) return 0;
    char path[256]="levels/";
    memcpy(path+7,file,(size_t)(end-file)+1);
    if (!value_profile(path,size) && !camera_profile(path,size) && size!=16553 && !(size==18682 && scene_path(path,"levels/areas.txt"))) return 0;
    return console_text(path,size,data,size);
}
