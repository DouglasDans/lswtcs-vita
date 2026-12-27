#pragma once
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

// Restrict changes to the verified mobile layouts. No file or save writes.
typedef struct { unsigned size; const char *file; char factor; } ZoomScene;
static const ZoomScene zoom_scenes[] = {
    {13879,"levels/episode_i/gungan/gungan_a/gungan_a.txt",'3'},
    {3926,"levels/episode_i/gungan/gungan_e/gungan_e.txt",'3'},
    {418,"levels/episode_iv/moseisley/moseisley_intro/moseisley_intro.txt",'3'},
    {9807,"levels/episode_v/hothbattle/hothbattle_b/hothbattle_b.txt",'2'},
    {22262,"levels/episode_v/hothbattle/hothbattle_c/hothbattle_c.txt",'2'},
    {16629,"levels/episode_v/hothbattle/hothbattle_d/hothbattle_d.txt",'2'},
    {13564,"levels/episode_v/hothbattle/hothbattle_e/hothbattle_e.txt",'2'},
    {37645,"levels/episode_vi/endorbattle/endorbattle_b/endorbattle_b.txt",'3'},
    {21815,"levels/episode_vi/endorbattle/endorbattle_c/endorbattle_c.txt",'3'}
};

static inline bool scene_path(const char *path, const char *expected) {
    if (!path || !expected) return false;
    while (*expected) {
        char c = *path++;
        if (c == '\\') c = '/';
        if (c >= 'A' && c <= 'Z') c += 'a' - 'A';
        if (c != *expected++) return false;
    }
    return *path == 0;
}

static inline bool scene_line(const char *path, unsigned size, char *line, int n) {
    if (!line || n <= 0 || n >= 512 || line[n]) return false;
    if (n == 20 && !memcmp(line,"lowendcamerazoom 1.",19)) {
        for (size_t i=0; i<sizeof zoom_scenes/sizeof zoom_scenes[0]; ++i) {
            const ZoomScene *s = &zoom_scenes[i];
            if (s->size == size && line[19] == s->factor && scene_path(path,s->file)) {
                line[19] = '0';
                return true;
            }
        }
    }
    // Restore the map's radial distance and height without moving the cursor.
    if (size == 40440 && n == 32 && !strcmp(line,"cam_height_above_terrain=0.75//1")
        && scene_path(path,"levels/map/map/map.txt")) {
        // The default NuFParGetWord separators include space, but not equals.
        memcpy(line+sizeof("cam_height_above_terrain")-1," 1.00",5);
        return true;
    }
    if (size == 40440 && n == 25 && !memcmp(line,"cam_dist_to_target_xz 2.",24)
        && (line[24]=='0' || line[24]=='2' || line[24]=='5')
        && scene_path(path,"levels/map/map/map.txt")) {
        memset(line+18,' ',3);
        line[22] = line[24]=='5' ? '3' : '2';
        line[24] = '0';
        return true;
    }
    if (size == 16960 && n >= 7 && !memcmp(line,"locator",7)
        && scene_path(path,"chars/customiser.txt")) {
        static const struct { const char *before, *after; } positions[] = {
            {"locator hathair 8 xoffset 0.01 yoffset -0.04", "locator hathair 8 xoffset .025 yoffset -0.02"},
            {"locator head 7 xoffset 0.0 yoffset 0.07", "locator head 7 xoffset .04 yoffset 0.05"},
            {"locator body 12 xoffset -0.0225 yoffset 0.01", "locator body 12 xoffset -0.0225 yoffset -.01"},
            {"locator hands 1 xoffset 0.0", "locator hands 1 xoffset .02"}
        };
        for (size_t i=0; i<sizeof positions/sizeof positions[0]; ++i) {
            if ((int)strlen(positions[i].before)==n && (int)strlen(positions[i].after)==n &&
                !memcmp(line,positions[i].before,n)) {
                memcpy(line,positions[i].after,n);
                return true;
            }
        }
    }
    return false;
}

static inline bool omit_camera_line(const char *path,unsigned size,const char *line,int n) {
    // Keep the native socket defaults where neither console supplies an
    // override. Skip the full directive before the engine dispatches it.
    if (size==40440 && n==21 && scene_path(path,"levels/map/map/map.txt") &&
        (!strcmp(line,"cam_look_ratio_y 0.25") || !strcmp(line,"cam_look_ratio_y 0.65") ||
         !strcmp(line,"cam_look_ratio_y 0.75"))) return true;
    if (size==32709 && ((n==25 && !strcmp(line,"cam_dist_to_target_xz 2.4")) ||
                        (n==24 && !strcmp(line,"offset_blend_y_ratio 0.8"))) &&
        scene_path(path,"levels/episode_vi/emperorfight/emperorfight_a/emperorfight_a.txt"))
        return true;
    return false;
}

// Android 2.0.2.02 NuFParOpen initializes a 512-byte inline line and a
// 256-byte filename. Refuse alternate layouts, wide input or truncated names.
enum { SCENE_SKIP_LINE = -2 };
static inline int scene_parser_line(unsigned char *parser, int n) {
    if (!parser || (n!=20 && n!=21 && n!=24 && n!=25 && n!=27 && n!=32 && n!=39 && n!=44) || parser[0x578]) return false;
    char *line;
    uint32_t cap, size;
    memcpy(&line,parser+0x50c,sizeof line);
    memcpy(&cap,parser+0x514,4);
    memcpy(&size,parser+0x574,4);
    if (cap!=512 || line!=(char *)parser+0x108 || (line[0]!='l' && line[0]!='c' && line[0]!='o') || line[n]) return false;
    const char *path=(char *)parser+8;
    if (!memchr(path,0,256)) return false;
    if (omit_camera_line(path,size,line,n)) return SCENE_SKIP_LINE;
    return scene_line(path,size,line,n);
}
