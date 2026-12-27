#include <assert.h>
#include "../source/console_values.h"

static char text[40441];
int main(void) {
    const char *path="levels/episode_iii/kashyyyk/kashyyyk_b/kashyyyk_b.txt";
    const char *block="door_start\r\nspline=\"door_from_beach\"\r\nlevel=\"kashyyyk_a\"\r\n"
                      "door_end\r\ndoor_start\r\nspline=\"door_to_swamp\"\r\n";
    strcpy(text+3159,block);
    assert(!console_text("other",16553,text,16553));
    assert(!console_text(path,16553,text,16552));
    text[3179]='?';
    assert(!console_text(path,16553,text,16553));
    strcpy(text+3159,block);
    assert(console_text(path,16553,text,16553)==1);
    assert(strstr(text+3159,"kashyyyk_a\"\n1_way\ndoor_end\ndoor_start\nspline=\"door_to_swamp\""));
    assert(strlen(text+3159)==strlen(block));
    assert(!console_text(path,16553,text,16553));
    memset(text,' ',6817);
    memcpy(text+5730,"fogr=0\r\nfogg=0\r\nfogb=0\r\n",24);
    memcpy(text+6192,"fogr=0\r\nfogg=0\r\nfogb=0\r\n",24);
    assert(console_text("levels/episode_i/maul/maul_e/maul_e.txt",6817,text,6817)==3);
    assert(!memcmp(text+5730,"fogr=49\nfogg=63\nfogb=81\n",24));
    assert(!memcmp(text+6192,"fogr=0\r\nfogg=0\r\nfogb=0\r\n",24));
    char map[]="cam_look_ratio_y 0.25\r\ncam_dist_to_target_xz 2.5\ncam_height_above_terrain=0.75//1";
    assert(console_text("levels/map/map/map.txt",40440,map,sizeof map-1)==3);
    assert(!strstr(map,"ratio") && strstr(map,"cam_dist_to_target    3.0"));
    assert(strstr(map,"cam_height_above_terrain 1.00"));
    assert(!console_text("levels/map/map/map.txt",40440,map,sizeof map-1));
    return 0;
}
