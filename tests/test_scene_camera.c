#include <assert.h>
#include "../source/scene_profile.h"

static int parse(const char *path, uint32_t bytes, const char *text, const char *expected) {
    unsigned char parser[0x584] = {0};
    char *line = (char *)parser + 0x108;
    uint32_t cap = 512;
    strcpy((char *)parser+8, path);
    strcpy(line, text);
    memcpy(parser+0x50c, &line, sizeof line);
    memcpy(parser+0x514, &cap, 4);
    memcpy(parser+0x574, &bytes, 4);
    int n = (int)strlen(text);
    parser[0x578] = 1;
    assert(!scene_parser_line(parser,n));
    parser[0x578] = 0;
    assert(!scene_parser_line(parser,n-1));
    int result = scene_parser_line(parser,n);
    assert(!strcmp(line,expected ? expected : text));
    assert(strlen(line) == strlen(text));
    if (expected) assert(!scene_parser_line(parser,n));
    return result;
}

int main(void) {
    const char *map = "LEVELS\\MAP\\MAP\\MAP.TXT";
    const char *boss = "levels/episode_vi/emperorfight/emperorfight_a/emperorfight_a.txt";
    const char *look[] = {"cam_look_ratio_y 0.25","cam_look_ratio_y 0.65","cam_look_ratio_y 0.75"};
    for (unsigned i=0; i<3; ++i) {
        assert(parse(map,40440,look[i],NULL) == SCENE_SKIP_LINE);
        assert(!parse(map,40441,look[i],NULL));
        assert(!parse(boss,40440,look[i],NULL));
    }
    assert(!parse(map,40440,"cam_look_ratio_y=0.5",NULL));
    assert(!parse(map,40440,"cam_look_ratio_y 0.35",NULL));
    assert(parse(map,40440,"cam_height_above_terrain=0.75//1",
                           "cam_height_above_terrain 1.00//1") == 1);
    assert(!parse(map,40440,"cam_height_above_terrain=0.75//2",NULL));
    assert(parse(boss,32709,"cam_dist_to_target_xz 2.4",NULL) == SCENE_SKIP_LINE);
    assert(parse(boss,32709,"offset_blend_y_ratio 0.8",NULL) == SCENE_SKIP_LINE);
    assert(!parse(map,32709,"offset_blend_y_ratio 0.8",NULL));
    assert(!parse(boss,32708,"cam_dist_to_target_xz 2.4",NULL));
    assert(!parse(boss,32709,"cam_dist_to_target_xz 2.5",NULL));
    assert(!parse(boss,32709,"cam_look_ratio_y 0.8",NULL));
}
