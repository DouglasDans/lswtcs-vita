#pragma once
#include "console_values.h"
#include <stdlib.h>

// Match the packaged Android 2.0.2.02 script, not the loose script with the
// same name. Offsets refer to the unmodified file. Every change is checked
// as a group before the loader uses the result.
typedef struct {
    uint16_t at, remove;
    const char *insert;
} ScriptEdit;

typedef struct {
    uint32_t archive_bytes;
    uint16_t count, item;
    uint32_t offset, length, source, result;
    const char *name;
    ScriptEdit edits[24];
} Encounter;
static const Encounter encounters[] = {
    // levels/episode_v/asteroidchase/asteroidchase_c/ai/level.scp
    {5238, 4, 4, 3111, 2125, 0x829fdb18u, 0x4b5914aeu, "level.scp", {
        {125, 155, ""},
        {733, 514, "0\" \"maxtime=2"},
        {1371, 20, ""},
        {1661, 20, ""},
        {1951, 20, ""},
    }},
    // levels/episode_i/podsprint/podsprint_a/ai/ai_sebulba.scp
    {6318, 5, 5, 5983, 333, 0x1eee7298u, 0x33f4b199u, "ai_sebulba.scp", {
        {218, 1, "0"},
    }},
    // levels/episode_v/asteroidchase/asteroidchase_d/ai/level.scp
    {6349, 5, 5, 4269, 2078, 0xaee3e9d4u, 0x1dc1f5f6u, "level.scp", {
        {276, 155, ""},
        {712, 385, ""},
    }},
    // levels/episode_ii/factory/factory_g/ai/level.scp
    {6524, 6, 6, 6208, 314, 0x7b8bf322u, 0x00812833u, "level.scp", {
        {29, 54, ""},
        {207, 22, ""},
        {238, 76, ""},
    }},
    // levels/anakinsflight/anakinsflight_c/ai/level.scp
    {7381, 6, 6, 4906, 2473, 0x140f392fu, 0xaa26b070u, "level.scp", {
        {125, 149, ""},
        {873, 0, "\t\tif NumInSetAlive \"1\" < 2 and\r\n\t\tif Timer > 3 goto RandomSpawn\r\n"},
        {904, 13, "RandomSpawn"},
        {936, 584, ""},
        {1536, 0, "\t\tCreateCreatures \"type=DroidStarfighter\" \"script=launch_tie\" \"locator_set=rand\" \"dont_set_on_surface\" \"off_screen\" \"addtoset=1\" \"yoffset=-5\"\t\t\r\n\t\tIdle \"1\"\r\n\t\tSetState \"Update\"\r\n"},
    }},
    // levels/episode_v/asteroidchase/asteroidchase_a/ai/level.scp
    {7479, 4, 4, 4799, 2678, 0x9b493eeau, 0x19256fc8u, "level.scp", {
        {125, 155, ""},
        {865, 646, "0\" \"maxtime=2"},
        {1635, 20, ""},
        {1924, 20, ""},
        {2214, 20, ""},
        {2504, 20, ""},
    }},
    // levels/episode_iii/kashyyyk/kashyyyk_c/ai/attack.scp
    {8825, 8, 5, 4312, 516, 0x32529a90u, 0x0a71dd1eu, "attack.scp", {
        {139, 1, "3"},
    }},
    // levels/episode_iii/kashyyyk/kashyyyk_c/ai/commander_left.scp
    {8825, 8, 6, 4830, 1956, 0x40445206u, 0xe4af1e5fu, "commander_left.scp", {
        {45, 33, ""},
        {90, 88, ""},
        {244, 162, "NumBaddies < 8 goto CallTroops"},
        {541, 169, ""},
        {781, 0, "\t\tif NumBaddies < 8 goto CallTroops\r\n"},
        {838, 176, ""},
        {1114, 0, "\t\tSetState \"SpawnLeft\"\r\n\t}\r\n}\r\nstate SpawnLeft {\r\n\tActions {\r\n"},
        {1132, 12, "\"mingroupsize=2\" \"maxgroupsize=3\" \"xspacing=0.1\" \"zspacing=0.4\""},
        {1292, 640, " \"not_grouped\"\r\n\t\tFacePlayer \"1.5\"\r\n\t\t"},
    }},
    // levels/episode_iii/kashyyyk/kashyyyk_c/ai/commander_right.scp
    {8825, 8, 7, 6788, 1983, 0x5e006c21u, 0xc0ffef3bu, "commander_right.scp", {
        {45, 33, ""},
        {92, 84, "Idle \"2"},
        {245, 164, "NumBaddies < 8 goto CallTroops"},
        {544, 171, ""},
        {786, 0, "\t\tif NumBaddies < 8 goto CallTroops\r\n"},
        {843, 177, ""},
        {1120, 0, "\t\tSetState \"SpawnRight\"\r\n\t}\r\n}\r\nstate SpawnRight {\r\n\tActions {\r\n"},
        {1138, 12, "\"mingroupsize=2\" \"maxgroupsize=3\" \"xspacing=0.1\" \"zspacing=0.4\""},
        {1303, 656, " \"not_grouped\"\r\n\t\tFacePlayer \"1.5\"\r\n\t\t"},
    }},
    // levels/episode_iv/tatooine/tatooine_e/ai/speeder.scp
    {9424, 6, 6, 8592, 830, 0x6abfb06au, 0xb903f62cu, "speeder.scp", {
        {50, 33, ""},
    }},
    // levels/episode_v/asteroidchase/asteroidchase_b/ai/level.scp
    {9681, 5, 5, 6448, 3231, 0x30a4c30fu, 0x89ab92edu, "level.scp", {
        {125, 155, ""},
        {994, 775, "0\" \"maxtime=2"},
        {1893, 20, ""},
        {2183, 20, ""},
        {2473, 20, ""},
        {2763, 20, ""},
        {3057, 20, ""},
    }},
    // levels/episode_v/hothbattle/hothbattle_d/ai/level1.scp
    {10156, 10, 10, 9599, 555, 0x782645b4u, 0xcff36fa5u, "level1.scp", {
        {107, 38, ""},
        {163, 0, "\t\tSetState Update\r\n"},
    }},
    // levels/episode_i/retakepalace/retake_f/ai/hiddendecka.scp
    {11474, 6, 5, 9756, 965, 0xcbaaa800u, 0x59171a43u, "hiddendecka.scp", {
        {70, 182, ""},
    }},
    // levels/episode_i/retakepalace/retake_f/ai/hiddendroids.scp
    {11474, 6, 6, 10723, 749, 0x936db831u, 0x86d0c4f3u, "hiddendroids.scp", {
        {70, 182, ""},
    }},
    // levels/bonus_gunship/bonus_gunship_b/ai/vehicle.scp
    {11620, 4, 4, 11094, 524, 0x1d48ef2bu, 0x18c96d08u, "vehicle.scp", {
        {29, 29, ""},
        {58, 34, ""},
        {189, 0, "\t\tSetState \"Update\"\r\n\t\tFollowPath \"WALK\"\r\n"},
        {466, 58, ""},
    }},
    // levels/episode_vi/deathstar2battle/deathstar2battle_a/ai/attack_tie.scp
    {11808, 7, 6, 6414, 907, 0xaa9b7299u, 0x851fa61au, "attack_tie.scp", {
        {45, 32, ""},
    }},
    // levels/episode_vi/deathstar2battle/deathstar2battle_a/ai/level.scp
    {11808, 7, 7, 7323, 4483, 0x64652465u, 0x64f6f36cu, "level.scp", {
        {112, 0, "\"groupsize=2\" "},
        {212, 14, ""},
        {259, 0, "\"groupsize=2\" "},
        {359, 14, ""},
        {406, 0, "\"groupsize=2\" "},
        {506, 14, ""},
        {522, 441, ""},
        {1542, 14, ""},
        {1696, 14, ""},
        {1854, 14, ""},
        {1905, 2, "  "},
        {2025, 2, "  "},
        {2145, 2, "  "},
        {2274, 2, "  "},
        {2399, 2, "  "},
        {2523, 2, "  "},
        {2643, 2, "  "},
        {2763, 2, "  "},
        {2892, 2, "  "},
        {3017, 2, "  "},
        {3294, 155, ""},
        {3609, 277, ""},
    }},
    // levels/episode_ii/gunship/gunship_b/ai/level.scp
    {12909, 4, 3, 11489, 669, 0xd8b4316au, 0xfd893a74u, "level.scp", {
        {312, 1, "6"},
    }},
    // levels/episode_ii/gunship/gunship_b/ai/vehicle.scp
    {12909, 4, 4, 12160, 747, 0x4b5a3565u, 0xc9bcfb85u, "vehicle.scp", {
        {29, 35, ""},
        {66, 29, ""},
        {97, 34, ""},
        {228, 0, "\t\tSetState \"Update\"\r\n"},
        {689, 58, ""},
    }},
    // levels/episode_iii/anewhope/anewhope_a/ai/attack.scp
    {13423, 8, 4, 10799, 442, 0x923bc7c5u, 0x04214a1cu, "attack.scp", {
        {85, 98, ""},
    }},
    // levels/episode_iii/anewhope/anewhope_a/ai/storm.scp
    {13423, 8, 5, 11243, 1124, 0x74784ac4u, 0x0e05fd62u, "storm.scp", {
        {324, 98, ""},
    }},
    // levels/episode_i/gungan/gungan_a/ai/storm.scp
    {13539, 9, 7, 3373, 865, 0x18e3d1d1u, 0x8e7fccbeu, "storm.scp", {
        {0, 310, ""},
        {339, 0, "\t\tif GotTriggerArea == 0 goto Enter\r\n\t\tif EitherPlayerInTriggerArea == 1.0 goto Enter\r\n"},
        {425, 16, "Idle"},
    }},
    // levels/episode_i/gungan/gungan_a/ai/level.scp
    {13539, 9, 8, 4240, 930, 0x3e0f5c86u, 0xf8c87512u, "level.scp", {
        {647, 95, ""},
    }},
    // levels/episode_iv/deathstarrescue/deathstarrescue_a/ai/hangar_trooper.scp
    {14973, 10, 9, 6734, 787, 0x93696feeu, 0xcc828058u, "hangar_trooper.scp", {
        {66, 33, ""},
    }},
    // levels/anakinsflight/anakinsflight_b/ai/launch_tie.scp
    {15005, 7, 3, 8033, 850, 0x87e94455u, 0x0305a442u, "launch_tie.scp", {
        {47, 32, ""},
    }},
    // levels/anakinsflight/anakinsflight_b/ai/att.scp
    {15005, 7, 4, 8885, 700, 0x0c7f3b2cu, 0xf6879b7du, "att.scp", {
        {29, 136, ""},
        {276, 0, "\t\tSetState \"Approach\"\r\n"},
        {642, 58, ""},
    }},
    // levels/anakinsflight/anakinsflight_b/ai/level.scp
    {15005, 7, 5, 9587, 2357, 0xa8def0feu, 0x4bada9beu, "level.scp", {
        {672, 1, "2"},
        {790, 1, "3"},
        {908, 1, "4"},
        {1026, 1, "5"},
        {1529, 1, "2"},
        {1786, 1, "3"},
        {2043, 1, "4"},
        {2300, 1, "5"},
    }},
    // levels/anakinsflight/anakinsflight_b/ai/level1.scp
    {15005, 7, 6, 11946, 2450, 0x93b491f1u, 0xff78629au, "level1.scp", {
        {29, 56, "\t}\r\n\tActions {\r\n\t\tSetState \"Update\"\r\n"},
    }},
    // levels/anakinsflight/anakinsflight_b/ai/mtt.scp
    {15005, 7, 7, 14398, 605, 0xda082779u, 0x2d5c4ae6u, "mtt.scp", {
        {29, 136, ""},
        {276, 0, "\t\tSetState \"Approach\"\r\n"},
        {547, 58, ""},
    }},
    // levels/episode_iii/kashyyyk/kashyyyk_b/ai/landing.scp
    {15261, 11, 9, 9805, 3511, 0x76ae5a2au, 0x92d140c6u, "landing.scp", {
        {14, 337, ""},
        {541, 0, "\t\tSetFormationCommander\r\n\t\tSnapWeaponOut \"keep_out=TRUE\"\r\n\t\tIgnoreWallSplines\r\n"},
    }},
    // levels/episode_iii/kashyyyk/kashyyyk_b/ai/level.scp
    {15261, 11, 10, 13318, 1012, 0xf5e82c80u, 0x2fda7d0eu, "level.scp", {
        {336, 1, "5"},
    }},
    // levels/episode_iii/kashyyyk/kashyyyk_b/ai/level1.scp
    {15261, 11, 11, 14332, 927, 0x1124c7f0u, 0xadd8616au, "level1.scp", {
        {111, 247, ""},
        {432, 136, ""},
        {911, 5, "Bas"},
    }},
    // levels/episode_v/hothbattle/hothbattle_a/ai/level1.scp
    {16928, 11, 11, 15956, 970, 0x4af9ec91u, 0x3b03db91u, "level1.scp", {
        {76, 79, ""},
        {173, 0, "\t\tSetState \"Update\"\r\n"},
        {280, 3, "< 5"},
        {289, 0, "\t\tif Random > 0.5 and\r\n"},
        {323, 0, "\t}\r\n"},
        {386, 0, "\t\tif NumInSetAlive \"1\" > 3 goto Update\r\n\t\tif AlwaysTrue == 1 goto RespawnProbe\r\n"},
        {555, 21, ""},
        {585, 385, ""},
    }},
    // levels/episode_iv/moseisley/moseisley_c/ai/level.scp
    {18030, 12, 12, 14173, 3855, 0xd7b8cb44u, 0x7cc0e3b8u, "level.scp", {
        {44, 231, ""},
        {627, 0, "\t\tSetState \"Start\"\r\n"},
        {710, 8, "_set=Walk"},
        {798, 8, "_set=Walk"},
        {889, 7, "_set=Walk"},
        {976, 7, "_set=Walk"},
        {1127, 14, ""},
        {1233, 14, ""},
        {1336, 14, ""},
        {1442, 14, ""},
        {1545, 14, ""},
        {1639, 14, ""},
        {1733, 14, ""},
        {1827, 14, ""},
        {1908, 158, ""},
        {2142, 295, "PreviousResult < 0.5 and"},
    }},
    // levels/episode_iv/blockaderunner/blockaderunner_a/ai/level.scp
    {18064, 6, 6, 14294, 3768, 0xe91bac3eu, 0x11870c35u, "level.scp", {
        {1885, 14, ""},
        {1991, 14, ""},
        {2455, 14, ""},
        {2561, 14, ""},
        {3081, 14, ""},
        {3187, 14, ""},
    }},
    // levels/episode_iv/blockaderunner/blockaderunner_c/ai/level.scp
    {18791, 7, 3, 1481, 2359, 0xeff6a9dau, 0x539dbf09u, "level.scp", {
        {1056, 206, ""},
        {1279, 272, ""},
        {2288, 43, ""},
    }},
    // levels/episode_iv/blockaderunner/blockaderunner_c/ai/lift_rebel.scp
    {18791, 7, 4, 3842, 2436, 0xaa6ad7a6u, 0x940cba0du, "lift_rebel.scp", {
        {38, 1, ""},
        {58, 25, "ObstacleAtStart \"obstacle5"},
    }},
    // levels/episode_iv/blockaderunner/blockaderunner_c/ai/lift_trooper.scp
    {18791, 7, 5, 6280, 1634, 0x7f4752efu, 0x16688536u, "lift_trooper.scp", {
        {20, 269, ""},
    }},
    // levels/episode_iv/blockaderunner/blockaderunner_c/ai/party.scp
    {18791, 7, 6, 7916, 2464, 0x251c6f62u, 0x6409e08fu, "party.scp", {
        {186, 346, "PrincessLeia"},
        {1832, 24, ""},
    }},
    // levels/newbonus/utapau/utapau_a/ai/level.scp
    {20104, 5, 3, 1328, 1143, 0xb47e339bu, 0xe8011285u, "level.scp", {
        {156, 52, ""},
        {258, 168, ""},
        {790, 353, ""},
    }},
    // levels/newbonus/utapau/utapau_a/ai/level1.scp
    {20104, 5, 4, 2473, 576, 0x39a32dd8u, 0x20e212beu, "level1.scp", {
        {248, 41, ""},
    }},
    // levels/episode_iii/cruiser/cruiser_b/ai/level.scp
    {20929, 9, 9, 20094, 833, 0x86ba82eeu, 0xeeef499fu, "level.scp", {
        {556, 270, ""},
    }},
    // levels/episode_v/hothescape/hothescape_b/ai/fishing.scp
    {20973, 6, 6, 19881, 1090, 0xa256f0a7u, 0x7a1a41c0u, "fishing.scp", {
        {67, 181, ""},
    }},
    // levels/episode_ii/dooku/dooku_c/ai/dooku.scp
    {21644, 6, 5, 4787, 10200, 0x128c6647u, 0x8b8e9e28u, "dooku.scp", {
        {2280, 145, ""},
        {2533, 381, ""},
        {5964, 145, ""},
        {6244, 381, ""},
        {9501, 143, ""},
        {9691, 311, ""},
    }},
    // levels/episode_ii/kamino/kamino_e/ai/jango.scp
    {21842, 9, 8, 12346, 6711, 0xd5789293u, 0xa500e1f4u, "jango.scp", {
        {374, 35, ""},
    }},
    // levels/episode_ii/kamino/kamino_e/ai/level.scp
    {21842, 9, 9, 19059, 2781, 0x4770bc20u, 0x677f598fu, "level.scp", {
        {668, 30, ""},
        {723, 118, ""},
    }},
    // levels/episode_vi/endorbattle/endorbattle_d/ai/level.scp
    {22346, 10, 10, 19524, 2820, 0x798f2da4u, 0x62698a83u, "level.scp", {
        {1979, 1, "3"},
        {2239, 1, "4"},
        {2425, 1, "6"},
    }},
    // levels/episode_i/maul/maul_d/ai/level.scp
    {22455, 9, 8, 6863, 2815, 0x8441b682u, 0x9681af02u, "level.scp", {
        {550, 299, ""},
    }},
    // levels/episode_v/hothbattle/hothbattle_e/ai/level.scp
    {22897, 9, 9, 19541, 3354, 0x3cac86c1u, 0x8b715192u, "level.scp", {
        {657, 370, ""},
        {1416, 408, ""},
        {2153, 354, ""},
        {2931, 423, ""},
    }},
    // levels/episode_vi/jabbaspalace/jabbaspalace_a/ai/level1.scp
    {23858, 8, 7, 20633, 1906, 0xeb5a3437u, 0x7cfb2b76u, "level1.scp", {
        {457, 0, "\t\tResetTimer\r\n"},
        {548, 1, "5"},
        {582, 40, ""},
        {1616, 1, "5"},
        {1650, 41, ""},
    }},
    // levels/episode_vi/jabbaspalace/jabbaspalace_a/ai/level2.scp
    {23858, 8, 8, 22541, 1315, 0x8be19bb4u, 0xa9259b02u, "level2.scp", {
        {297, 0, "\t\tResetTimer\r\n"},
        {359, 1, "5"},
        {390, 42, ""},
    }},
    // levels/episode_iv/blockaderunner/blockaderunner_d/ai/level.scp
    {25950, 10, 10, 20832, 5116, 0xcbe86e39u, 0xf356dea2u, "level.scp", {
        {3066, 14, ""},
        {3176, 14, ""},
        {3683, 14, ""},
        {3793, 14, ""},
        {4150, 5, "storm"},
        {4300, 14, ""},
        {4359, 64, "beachtrooper\" \"script=spawned_trooper\" \"addtoset=3"},
    }},
    // levels/episode_vi/sarlaccpit/sarlaccpit_c/ai/level.scp
    {26961, 4, 3, 1368, 9329, 0x05dd2c79u, 0x857e147du, "level.scp", {
        {1209, 1, "6"},
        {1254, 1, "6"},
        {1299, 1, "6"},
        {1344, 1, "6"},
        {1535, 1, "3"},
        {1713, 1, "3"},
        {1891, 1, "3"},
        {2069, 1, "3"},
        {2146, 1, "1"},
        {2298, 1, "1"},
        {2450, 1, "1"},
        {2602, 1, "1"},
    }},
    // levels/bonus_gunship/bonus_gunship_a/ai/vehicle.scp
    {26971, 4, 4, 26210, 759, 0x6a55a65au, 0x8e580a91u, "vehicle.scp", {
        {197, 29, ""},
        {226, 34, ""},
        {356, 0, "\t\tSetState \"Update\"\r\n\t\tFollowPath \"WALK\"\r\n"},
    }},
    // levels/episode_ii/jedi/jedi_b/ai/level.scp
    {27985, 11, 11, 22188, 5795, 0x6feef849u, 0x4fee7e1fu, "level.scp", {
        {528, 164, ""},
        {1047, 676, ""},
        {2144, 164, ""},
        {2659, 701, ""},
        {3810, 164, ""},
        {4314, 661, ""},
    }},
    // levels/episode_iv/tatooine/tatooine_b/ai/level2.scp
    {28061, 11, 11, 25068, 2991, 0x3ef47ea5u, 0x4ecf6f41u, "level2.scp", {
        {771, 14, ""},
        {905, 14, ""},
        {1039, 14, ""},
        {1435, 14, ""},
        {1516, 158, ""},
        {1835, 326, ""},
    }},
    // levels/episode_vi/jabbaspalace/jabbaspalace_d/ai/level1.scp
    {28105, 7, 5, 24282, 1197, 0x4a249a5du, 0x5cbb61f1u, "level1.scp", {
        {144, 0, "\t\tResetTimer\r\n"},
        {206, 1, "5"},
        {237, 42, ""},
    }},
    // levels/episode_vi/jabbaspalace/jabbaspalace_d/ai/level2.scp
    {28105, 7, 6, 25481, 1251, 0x7f32a26eu, 0xb1800482u, "level2.scp", {
        {198, 0, "\t\tResetTimer\r\n"},
        {260, 1, "5"},
        {291, 42, ""},
    }},
    // levels/episode_vi/jabbaspalace/jabbaspalace_d/ai/level3.scp
    {28105, 7, 7, 26734, 1369, 0xe9d22eecu, 0x5515153fu, "level3.scp", {
        {263, 1, "5"},
        {294, 42, ""},
    }},
    // levels/episode_vi/jabbaspalace/jabbaspalace_b/ai/level1.scp
    {29115, 5, 4, 24906, 1397, 0x07059db7u, 0x3af8d18bu, "level1.scp", {
        {297, 1, "3"},
        {493, 1, "3"},
        {537, 0, "\t\tResetTimer\r\n"},
        {678, 1, "5"},
        {713, 41, ""},
        {1098, 1, "5"},
        {1133, 41, ""},
    }},
    // levels/episode_vi/jabbaspalace/jabbaspalace_b/ai/level.scp
    {29115, 5, 5, 26305, 2808, 0x636d5ec8u, 0xf8cd9ec8u, "level.scp", {
        {0, 98, ""},
        {1817, 19, "obj=plat_cp30_01\" \"checkvisible\" \"on_frames=lastframetolastframe"},
        {1913, 19, "obj=plat_r2d2_01\" \"checkvisible\" \"on_frames=lastframetolastframe"},
    }},
    // levels/episode_ii/gunship/gunship_a/ai/vehicle.scp
    {30064, 4, 4, 29242, 820, 0x75c53584u, 0x056e0335u, "vehicle.scp", {
        {197, 29, ""},
        {226, 34, ""},
        {357, 0, "\t\tSetState \"Update\"\r\n\t\tFollowPath \"WALK\"\r\n"},
        {762, 58, ""},
    }},
    // levels/episode_ii/kamino/kamino_d/ai/level.scp
    {30111, 8, 8, 27083, 3026, 0xc459913fu, 0x542d76f4u, "level.scp", {
        {1593, 794, ""},
    }},
    // levels/episode_i/negotiations/negotiations_c/ai/party.scp
    {30193, 11, 5, 3329, 591, 0x2b3f1a95u, 0x29c6ba95u, "party.scp", {
        {210, 1, "2"},
        {395, 1, "2"},
    }},
    // levels/episode_i/negotiations/negotiations_c/ai/droideka.scp
    {30193, 11, 7, 4521, 1750, 0xf0831eebu, 0xdc8815c3u, "droideka.scp", {
        {692, 15, ""},
        {1130, 15, ""},
        {1375, 23, ""},
    }},
    // levels/episode_iii/kashyyyk/kashyyyk_a/ai/block.scp
    {31360, 13, 9, 27277, 565, 0xce6e8288u, 0xc529640cu, "block.scp", {
        {0, 221, ""},
        {356, 15, ""},
        {494, 23, ""},
    }},
    // levels/episode_iii/kashyyyk/kashyyyk_a/ai/wookie1.scp
    {31360, 13, 10, 27844, 1122, 0x57bf5500u, 0x26ec3cf8u, "wookie1.scp", {
        {68, 43, ""},
        {266, 15, ""},
        {638, 23, ""},
    }},
    // levels/episode_iii/kashyyyk/kashyyyk_a/ai/wookie2.scp
    {31360, 13, 11, 28968, 1145, 0x452c1c7cu, 0x9e0f25cdu, "wookie2.scp", {
        {68, 43, ""},
        {266, 15, ""},
        {638, 23, ""},
    }},
    // levels/episode_iii/kashyyyk/kashyyyk_a/ai/wookie3.scp
    {31360, 13, 12, 30115, 1145, 0x44a2a854u, 0xa4e60445u, "wookie3.scp", {
        {68, 43, ""},
        {266, 15, ""},
        {638, 23, ""},
    }},
    // levels/episode_iv/moseisley/moseisley_a/ai/level.scp
    {32699, 11, 10, 9164, 6413, 0xf78c38f1u, 0x2d91b660u, "level.scp", {
        {2159, 14, "\t"},
        {2299, 14, "\t"},
        {2439, 14, "\t"},
        {2801, 1158, ""},
        {4957, 173, ""},
    }},
    // levels/episode_i/negotiations/negotiations_a/ai/deactivated.scp
    {35328, 13, 12, 12431, 1171, 0x9d789a42u, 0xb3bec0e3u, "deactivated.scp", {
        {0, 271, ""},
    }},
    // levels/episode_v/cloudcityescape/cloudcityescape_c/ai/level.scp
    {36393, 7, 7, 28669, 7722, 0x3d64dc3cu, 0x6e124098u, "level.scp", {
        {3884, 36, ""},
        {4023, 36, ""},
        {4091, 278, ""},
    }},
    // levels/episode_vi/sarlaccpit/sarlaccpit_a/ai/galley_snipers.scp
    {44320, 8, 6, 4812, 671, 0xd621412du, 0xded80218u, "galley_snipers.scp", {
        {120, 1, " "},
    }},
    // levels/episode_iv/deathstarescape/deathstarescape_c/ai/level.scp
    {47187, 16, 13, 32360, 3859, 0xfbf82c2cu, 0x1b80a259u, "level.scp", {
        {1901, 131, ""},
        {2546, 2, ""},
        {2595, 2, ""},
        {2739, 56, ""},
        {2838, 2, ""},
        {2892, 2, ""},
        {2933, 2, ""},
        {3023, 0, "\t\tif ObstacleAtStart \"obstacle24\" == 0 goto DoorClosed\r\n"},
        {3167, 0, "state DoorClosed\r\n{\r\nConditions\r\n{\r\n\t\tif ObstacleAtStart \"obstacle24\" == 0 goto DoorClosed\r\nif Timer > 7 goto Update\r\n}\r\nActions\r\n{\r\nResetTimer\r\n}\r\n}\r\n"},
        {3361, 2, ""},
        {3378, 2, ""},
        {3383, 2, ""},
        {3398, 2, ""},
        {3404, 2, ""},
        {3410, 2, ""},
        {3422, 2, ""},
        {3428, 2, ""},
        {3569, 2, ""},
        {3710, 2, ""},
        {3762, 2, ""},
        {3785, 2, ""},
        {3791, 2, ""},
        {3798, 61, ""},
    }},
    // levels/episode_iv/deathstarescape/deathstarescape_c/ai/level1.scp
    {47187, 16, 14, 36221, 835, 0x213203d4u, 0xe79c05f3u, "level1.scp", {
        {194, 56, ""},
        {314, 0, "\t\tif BuildItComplete \"buildit1\" == 0 and\r\n\t\tif NumInSetAlive \"2\" < 2 goto Spawn\r\n\t\tif Timer > 2 and\r\n\t\tif ObstacleAtEnd \"obstacle24\" == 1 and\r\n"},
        {697, 138, ""},
    }},
    // levels/episode_iv/deathstarescape/deathstarescape_c/ai/level3.scp
    {47187, 16, 16, 41504, 5681, 0xcdfebdb5u, 0x23443c82u, "level3.scp", {
        {157, 178, ""},
        {685, 1, "10"},
        {1001, 1, "10"},
        {1320, 1, "10"},
        {1649, 1, "10"},
        {1859, 1853, "10"},
        {4102, 94, ""},
        {4258, 2, "25"},
        {4366, 191, ""},
        {5107, 440, ""},
    }},
    // levels/episode_iv/blockaderunner/blockaderunner_b/ai/ai_vader2.scp
    {48994, 15, 13, 10874, 2343, 0x3d19dadau, 0x0ee1fd6eu, "ai_vader2.scp", {
        {1574, 14, ""},
    }},
    // levels/episode_vi/emperorfight/emperorfight_a/ai/party.scp
    {50923, 10, 8, 20469, 4381, 0xfbfda40au, 0x1754b709u, "party.scp", {
        {1154, 111, ""},
        {1650, 1588, ""},
    }},
    // levels/episode_v/cloudcityescape/cloudcityescape_a/ai/level.scp
    {52122, 14, 13, 43473, 4457, 0x0d9d45b4u, 0x8e98bde4u, "level.scp", {
        {2897, 36, ""},
        {2994, 90, ""},
    }},
    // levels/episode_v/cloudcityescape/cloudcityescape_a/ai/level1.scp
    {52122, 14, 14, 47932, 4188, 0xc44ff1bau, 0x25fceccau, "level1.scp", {
        {269, 205, ""},
        {1448, 595, ""},
        {2074, 36, ""},
        {2271, 30, ""},
        {2468, 384, ""},
    }},
    // levels/map/map/ai/party.scp
    {64085, 16, 16, 54250, 9833, 0xf09b3fbfu, 0x00cf9befu, "party.scp", {
        {14, 94, ""},
        {9695, 5, "Base"},
    }},
    // levels/episode_i/retakepalace/retake_g/ai/droids1.scp
    {66790, 13, 12, 64938, 953, 0x6d2b5aaeu, 0x5a2dd9ddu, "droids1.scp", {
        {70, 178, ""},
    }},
    // levels/episode_i/retakepalace/retake_g/ai/droids2.scp
    {66790, 13, 13, 65893, 895, 0x22a56c4cu, 0x676f702fu, "droids2.scp", {
        {70, 179, ""},
    }},
    // levels/episode_iv/moseisley/moseisley_d/ai/level.scp
    {88157, 15, 5, 5561, 6213, 0x7439be8eu, 0x5bcb53e2u, "level.scp", {
        {5936, 0, "\t\tIdle \"1\"\r\n"},
        {6120, 12, ""},
    }},
    // levels/episode_iv/moseisley/moseisley_d/ai/level3.scp
    {88157, 15, 13, 26099, 3103, 0xaf7ad5d5u, 0x0aaea3d4u, "level3.scp", {
        {1143, 14, ""},
        {1281, 14, ""},
        {1419, 14, ""},
        {1557, 14, ""},
        {1623, 470, ""},
    }},
    // levels/episode_iv/moseisley/moseisley_d/ai/level1.scp
    {88157, 15, 14, 29204, 4846, 0x76784eddu, 0x81a4294fu, "level1.scp", {
        {1297, 14, ""},
        {2336, 14, ""},
        {3373, 14, ""},
        {3531, 215, ""},
        {4086, 375, "\tResetTimer \"mintime=0\" \"maxtime=0.8\""},
    }},
    // levels/episode_vi/speederchase/speederchase_a/ai/level3.scp
    {91900, 16, 14, 84406, 5362, 0x6bc10e57u, 0x4bc3df25u, "level3.scp", {
        {805, 30, ""},
        {867, 172, ""},
        {1995, 30, ""},
        {2057, 172, ""},
        {3185, 30, ""},
        {3247, 172, ""},
        {4430, 30, ""},
        {4492, 172, ""},
    }},
    // levels/episode_vi/speederchase/speederchase_a/ai/melee_walker.scp
    {91900, 16, 15, 89770, 579, 0x5f8dc2b3u, 0x1d32160bu, "melee_walker.scp", {
        {301, 82, ""},
        {520, 59, ""},
    }},
    // levels/episode_vi/speederchase/speederchase_a/ai/ai_atat.scp
    {91900, 16, 16, 90351, 1547, 0x7db1fe86u, 0x80c30952u, "ai_atat.scp", {
        {28, 183, ""},
        {654, 6, "AttackPlayer"},
        {694, 0, "\t\tEngageOpponent \"static\" \"firerange=50\"\r\n"},
        {709, 6, "AttackPlayer"},
        {739, 178, "EitherPlayerInTriggerArea \"Platform\" == 0 goto Base"},
        {1038, 0, "\t\tPressActionButton\r\n\t\tIdle \"mintime=1\" \"maxtime=2\"\r\n\t\tSetState \"AttackPlayer\"\r\n"},
        {1047, 500, ""},
    }},
};

static inline uint32_t script_signature(const char *data, unsigned n) {
    uint32_t value = 2166136261u;
    for (unsigned i = 0; i < n; ++i) value = (value ^ (uint8_t)data[i]) * 16777619u;
    return value;
}

static inline bool apply_encounter(const Encounter *profile, char *data, unsigned n) {
    if (!profile || !data || n < 2 || n != profile->length || n > 16384 ||
        script_signature(data,n) != profile->source) return false;
    // Scratch lives only during this read. Retain the original on any mismatch.
    char *out = malloc(n);
    if (!out) return false;
    unsigned cursor=0, used=0;
    bool accepted=false;
    for (unsigned i=0; i<sizeof profile->edits/sizeof profile->edits[0]; ++i) {
        ScriptEdit e = profile->edits[i];
        if (!e.insert) break;
        if (e.at < cursor || e.at > n || e.remove > n-e.at) goto done;
        unsigned copy = e.at - cursor;
        size_t extra = strlen(e.insert);
        if (copy > n-used || extra > n-used-copy) goto done;
        memcpy(out+used,data+cursor,copy);
        used += copy;
        memcpy(out+used,e.insert,extra);
        used += extra;
        cursor = e.at+e.remove;
    }
    if (n-cursor > n-used) goto done;
    memcpy(out+used,data+cursor,n-cursor);
    used += n-cursor;
    if (used < n) {
        while (used && (out[used-1]=='\r' || out[used-1]=='\n')) --used;
        if (used > n-2) goto done;
        memset(out+used,' ',n-2-used);
        // Split large gaps into short blank lines for the native line reader.
        for (unsigned pos=used; pos+256<n; pos+=256) memcpy(out+pos,"\r\n",2);
        out[n-2]='\r';
        out[n-1]='\n';
    }
    if (script_signature(out,n) != profile->result) goto done;
    memcpy(data,out,n);
    accepted=true;
done:
    free(out);
    return accepted;
}

// Sorted by archive size, then item. Unrelated package reads only need
// a lower bound lookup, even as more levels acquire overrides.
static inline unsigned first_archive(uint32_t bytes) {
    unsigned left=0, right=sizeof encounters/sizeof encounters[0];
    while (left<right) {
        unsigned mid=left+(right-left)/2;
        if (encounters[mid].archive_bytes<bytes) left=mid+1;
        else right=mid;
    }
    return left;
}

static inline bool match_encounter(unsigned char *pack, unsigned item, char *data, unsigned n) {
    if (!pack || !data || !item || !n || pack_word(pack)!=0x1234567a) return false;
    uint32_t bytes=pack_word(pack+8);
    for (unsigned i=first_archive(bytes); i<sizeof encounters/sizeof encounters[0]; ++i) {
        const Encounter *e=&encounters[i];
        if (e->archive_bytes!=bytes || e->item>item) break;
        if (e->length!=n || e->item!=item ||
            pack_word(pack+4)!=e->count || data!=(char *)pack+e->offset) continue;
        const unsigned char *entry=pack+24+(item-1)*28;
        unsigned at=pack_word(entry);
        if (at<24+28u*e->count || at>=e->offset || strlen(e->name)>=e->offset-at ||
            pack_word(entry+4)!=e->offset || pack_word(entry+8)!=n ||
            !scene_path((char *)pack+at,e->name)) continue;
        return apply_encounter(e,data,n);
    }
    return false;
}
