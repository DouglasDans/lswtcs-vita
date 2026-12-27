#include <assert.h>
#include <string.h>
#include "../source/story_scripts.h"

int main(void) {
    const char negotiation[] = "Level\r\nLevel2\r\nLevel3\r\nmtt_droid\r\ndroideka\r\nparty\r\npkdroid\r\nstap";
    const char palace[] = "Party\r\nLevel\r\nLevel1\r\nFreePlay\r\nspeeder\r\n";
    StoryData a = story_list(negotiation, sizeof negotiation - 1);
    StoryData b = story_list(palace, sizeof palace - 1);
    assert(a.bytes && a.length == strlen(a.bytes) && a.length == 74);
    assert(b.bytes && b.length == strlen(b.bytes) && b.length == 49);
    assert(!memcmp(a.bytes, negotiation, sizeof negotiation - 1));
    assert(!memcmp(b.bytes, palace, sizeof palace - 1));
    assert(!strcmp(a.bytes + sizeof negotiation - 1, "\r\nLevel4\r\n"));
    assert(!strcmp(b.bytes + sizeof palace - 1, "Level2\r\n"));
    assert(!story_list(NULL, 41).bytes);
    assert(!story_list(a.bytes, a.length).bytes);
    assert(!story_list(b.bytes, b.length).bytes);
    assert(!story_list(palace, sizeof palace).bytes);
    char changed[sizeof palace];
    memcpy(changed, palace, sizeof palace);
    changed[7] = 'Z';
    assert(!story_list(changed, sizeof palace - 1).bytes);

    StoryData dodge = story_script("Levels\\Episode_I\\Negotiations\\Negotiations_C\\AI\\Level4.scp");
    StoryData slam = story_script("levels/episode_i/retakepalace/retake_a/ai/level2.scp");
    assert(dodge.bytes && dodge.length == strlen(dodge.bytes));
    assert(slam.bytes && slam.length == strlen(slam.bytes));
    assert(strstr(dodge.bytes, "FreePlay == 0") && strstr(dodge.bytes, "HintAvailable \"613\""));
    assert(strstr(dodge.bytes, "SetHint \"id=613\""));
    assert(strstr(slam.bytes, "FreePlay == 0") && strstr(slam.bytes, "HintAvailable \"1546\""));
    assert(strstr(slam.bytes, "EitherPlayerInTriggerArea \"R2Hint\"") && strstr(slam.bytes, "Timer > 1"));
    assert(strstr(slam.bytes, "SetHint \"id=1546\""));
    assert(!strstr(dodge.bytes, "SetHintComplete") && !strstr(slam.bytes, "SetHintComplete"));
    assert(!story_script("levels/episode_i/retakepalace/retake_a/ai/level1.scp").bytes);
    assert(!story_script("levels/episode_i/negotiations/negotiations_c/ai/level2.scp").bytes);
    assert(!story_script("levels/episode_i/negotiations/negotiations_a/ai/level4.scp").bytes);
    assert(!story_script("level4.scp").bytes);
    assert(!story_script(NULL).bytes);
    return 0;
}
