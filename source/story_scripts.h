#pragma once
#include <stddef.h>
#include <string.h>
#include "scene_profile.h"

typedef struct {
    const char *bytes;
    size_t length;
} StoryData;

// These are the two complete script.txt manifests inside Android 2.0.2.02
// ai.pak files. The loose files are not authoritative. Append an unused
// LevelN after all existing processors, never replace the platform scripts.
static inline StoryData story_list(const void *data, size_t length) {
    static const char negotiations[] =
        "Level\r\nLevel2\r\nLevel3\r\nmtt_droid\r\ndroideka\r\nparty\r\npkdroid\r\nstap"
        "\r\nLevel4\r\n";
    static const char palace[] =
        "Party\r\nLevel\r\nLevel1\r\nFreePlay\r\nspeeder\r\n"
        "Level2\r\n";
    if (data && length == sizeof negotiations - sizeof "\r\nLevel4\r\n" &&
        !memcmp(data, negotiations, length))
        return (StoryData){negotiations, sizeof negotiations - 1};
    if (data && length == sizeof palace - sizeof "Level2\r\n" &&
        !memcmp(data, palace, length))
        return (StoryData){palace, sizeof palace - 1};
    return (StoryData){0};
}

static inline StoryData story_script(const char *path) {
    // Use the native availability check so the player's hint preferences,
    // previous progress and cooldown apply. Do not mark hints complete.
    static const char dodge[] =
        "state Base {\r\n"
        "Conditions {\r\n"
        "if FreePlay == 0 and\r\n"
        "if HintAvailable \"613\" == 1 goto DodgeTip\r\n"
        "}\r\nActions {\r\n}\r\n}\r\n"
        "state DodgeTip {\r\n"
        "Conditions {\r\n}\r\nActions {\r\n"
        "SetHint \"id=613\"\r\n"
        "SetState \"Base\"\r\n"
        "}\r\n}\r\n";
    // The console uses 630. Only 1546 has a registered Android hint entry
    // for the same double jump followed by Square.
    static const char slam[] =
        "state Base {\r\n"
        "Conditions {\r\n"
        "if FreePlay == 0 and\r\n"
        "if Timer > 1 and\r\n"
        "if EitherPlayerInTriggerArea \"R2Hint\" == 1 and\r\n"
        "if HintAvailable \"1546\" == 1 goto SlamTip\r\n"
        "}\r\nActions {\r\nResetTimer\r\n}\r\n}\r\n"
        "state SlamTip {\r\n"
        "Conditions {\r\n}\r\nActions {\r\n"
        "SetHint \"id=1546\"\r\n"
        "SetState \"Base\"\r\n"
        "}\r\n}\r\n";
    if (scene_path(path, "levels/episode_i/negotiations/negotiations_c/ai/level4.scp"))
        return (StoryData){dodge, sizeof dodge - 1};
    if (scene_path(path, "levels/episode_i/retakepalace/retake_a/ai/level2.scp"))
        return (StoryData){slam, sizeof slam - 1};
    return (StoryData){0};
}
