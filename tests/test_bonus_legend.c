#include <assert.h>
#include "../source/context_prompts.h"

int main(void) {
    unsigned char levels[2 * 324] = {0}, areas[2 * 156] = {0};
    const unsigned char *level_data = levels, *area_data = areas;
    int arcade = 0, level = 1, count = 2;
    BonusDisplay display = {&arcade, &level, &count, &count, &level_data, &area_data};
    char *strings[1805] = {[726]="Select", [727]="Back"};
    char text[112];
    const uintptr_t site = 0x22bea8;
    const float dim = 0.333f;
    levels[324 + 175] = 1;
    areas[156 + 123] = 5;
    assert(bonus_legend(text,sizeof text,strings,site,16,1,0,726,727,dim,&display));
    assert(!strcmp(text,"X  Select      O  Back"));
    areas[156 + 123] = 4;
    assert(bonus_legend(text,sizeof text,strings,site,16,1,0,726,727,dim,&display));
    assert(!strcmp(text,"O  Back"));
    levels[324 + 175] = 255;
    assert(!bonus_level_selectable(&display));
    levels[324 + 175] = 2;
    assert(!bonus_level_selectable(&display));
    level = -1;
    assert(!bonus_level_selectable(&display));
    level = count;
    assert(!bonus_level_selectable(&display));
    level_data = area_data = NULL;
    level = 0;
    assert(!bonus_level_selectable(&display));

    // Arcade draws a full-strength Select only for an available Start row.
    arcade = 1;
    assert(bonus_legend(text,sizeof text,strings,site,16,1,0,726,727,dim,&display));
    assert(!strcmp(text,"O  Back"));
    assert(bonus_legend(text,sizeof text,strings,site,16,1,0,726,727,1.0f,&display));
    assert(!strcmp(text,"X  Select      O  Back"));
    assert(!bonus_legend(text,sizeof text,strings,site,15,1,0,726,727,dim,&display));
    assert(!bonus_legend(text,sizeof text,strings,site+4,16,1,0,726,727,dim,&display));
    assert(!bonus_legend(text,sizeof text,strings,site,16,1,1,726,727,dim,&display));
    assert(!bonus_legend(text,sizeof text,strings,site,16,0,0,726,727,dim,&display));
    assert(!bonus_legend(text,sizeof text,strings,site,16,1,0,726,727,0.5f,&display));
    assert(!bonus_legend(text,sizeof text,strings,site,16,1,0,726,727,dim,NULL));
    assert(!bonus_legend(text,sizeof text,strings,site,16,1,0,-1,727,dim,&display));
    assert(!bonus_legend(text,sizeof text,strings,site,16,1,0,726,-1,dim,&display));
    assert(!bonus_legend(text,3,strings,site,16,1,0,726,727,dim,&display));
    return 0;
}
