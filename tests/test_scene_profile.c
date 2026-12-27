#include <assert.h>
#include <string.h>
#include "../source/scene_profile.h"
int main(void) {
    char zoom[] = "lowendcamerazoom 1.2";
    char hands[] = "locator hands 1 xoffset 0.0";
    char map[] = "cam_dist_to_target_xz 2.5";
    assert(!scene_line("levels/dummy.txt",9807,zoom,strlen(zoom)));
    assert(!scene_line("levels/episode_v/hothbattle/hothbattle_b/hothbattle_b.txt",1,zoom,strlen(zoom)));
    assert(scene_line("LEVELS\\EPISODE_V\\HOTHBATTLE\\HOTHBATTLE_B\\HOTHBATTLE_B.TXT",9807,zoom,strlen(zoom)));
    assert(!strcmp(zoom,"lowendcamerazoom 1.0"));
    assert(!scene_line("chars/collection.txt",16960,hands,strlen(hands)));
    assert(scene_line("chars/customiser.txt",16960,hands,strlen(hands)));
    assert(!strcmp(hands,"locator hands 1 xoffset .02"));
    assert(scene_line("levels/map/map/map.txt",40440,map,strlen(map)));
    assert(!strcmp(map,"cam_dist_to_target    3.0"));
    assert(!scene_line("levels/map/map/map.txt",40440,map,strlen(map)));
    unsigned char parser[0x584]={0};
    char *line = (char *)parser + 0x108;
    strcpy((char *)parser+8,"levels/map/map/map.txt");
    strcpy(line,"cam_dist_to_target_xz 2.2");
    uint32_t cap=512,size=40440;
    memcpy(parser+0x50c,&line,sizeof line);
    memcpy(parser+0x514,&cap,4);
    memcpy(parser+0x574,&size,4);
    parser[0x578]=1;
    assert(!scene_parser_line(parser,strlen(line)));
    parser[0x578]=0;
    assert(!scene_parser_line(parser,0) && !scene_parser_line(parser,512));
    assert(!scene_parser_line(parser,strlen(line)-1));
    assert(scene_parser_line(parser,strlen(line)));
    assert(!strcmp(line,"cam_dist_to_target    2.0"));
}
