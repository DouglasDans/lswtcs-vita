#pragma once
#include "maul_route.h"
#include "city_flow.h"

// Linked scene files come from the same Levels.dat as the AI package.
// The optional flow stays in memory until its own NuFileClose.
typedef struct {
    unsigned giz_size;
    bool (*adjust)(unsigned char *);
    const char *flow;
    unsigned offset, source_size, source_hash, flow_size, flow_hash;
    const ScriptEdit *edits;
    unsigned count;
} SceneExtension;

// Both consoles reserve obstacle6 before obstacle7. The empty record has
// no meshes. Keep the moving local bridge_C_06 clip at its full length.
static inline bool swamp_platform(unsigned char *giz) {
    if (!giz || pack_word(giz+19)!=6521 || giz[24]!=37 ||
        memcmp(giz+753,"obstacle7",10) || memcmp(giz+27014,"panel1",6)) return false;
    memmove(giz+865,giz+753,27296-753);
    giz[19]=233;
    giz[24]=38;
    unsigned char *record=giz+753;
    memset(record,0,112);
    memcpy(record,"obstacle6",10);
    static const float pose[]={
        -2.7660598755f,0.5638799667f,0.2209799886f,
        -2.7660598755f,0.5638799667f,0.2209799886f,
        0.f,0.5f,0.5f,0.5f,0.5f
    };
    memcpy(record+16,pose,sizeof pose);
    record[72]=255;
    record[73]=3;
    const float scales[]={1.f,1.f},speed=1.75f;
    memcpy(record+75,scales,sizeof scales);
    memcpy(record+106,&speed,4);
    return true;
}

static const SceneExtension swamp_files={.giz_size=27408,.adjust=swamp_platform};

// One of the local door animations already contains the missing panel.
// Reuse its complete motion record in DARK_DOOR.
static inline bool mos_dark_door(unsigned char *giz) {
    if (!giz || pack_word(giz+19)!=4012 || giz[2745]!=2 ||
        memcmp(giz+2773,"door_6_1",9) || memcmp(giz+2909,"door_3_1",9)) return false;
    memmove(giz+2820,giz+2796,33884-2796);
    memcpy(giz+2796,giz+2932,24);
    giz[19]+=24;
    giz[2745]=3;
    return true;
}

// Separate the Force opening motion (1..4) from the obstacle motion
// (4..128). Move the five clips out of SpareObjects before removing it.
static inline bool palace_cover(unsigned char *giz) {
    if (!giz || pack_word(giz+19)!=3983 || giz[24]!=25 ||
        memcmp(giz+3766,"SpareObjects",13) || memcmp(giz+3842,"bonus_cover1",13) ||
        pack_word(giz+7121)!=722 || memcmp(giz+7308,"handle_a",9)) return false;
    unsigned char clips[128];
    memcpy(clips,giz+3841,sizeof clips);
    uint32_t size=3743;
    memcpy(giz+19,&size,4);
    giz[24]=24;
    const float start=4.f;
    static const uint16_t starts[]={3616,3640,3664,3688,3715};
    for (unsigned i=0;i<5;i++) memcpy(giz+starts[i],&start,4);
    memmove(giz+3766,giz+4006,3301);
    memmove(giz+7195,giz+7430,11993);
    memcpy(giz+7067,clips,sizeof clips);
    size=727;
    memcpy(giz+6881,&size,4);
    const float scale=1.f;
    memcpy(giz+7207,&scale,4);
    // Lever target coordinates in the compacted file.
    const uint32_t left=0xbef082ad, right=0xbecfa7d6;
    memcpy(giz+17368,&left,4);
    memcpy(giz+17422,&right,4);
    return true;
}

static const SceneExtension mos_files={.giz_size=33908,.adjust=mos_dark_door};

// Drop the mobile SpareObjects and sum boxes, then remap linked IDs.
static const ScriptEdit jabba_links[]={
    {2930,3,"112"},{3285,3,"113"},{3640,3,"114"},{3993,3,"115"},
    {4346,3,"104"},{4705,3,"105"},{5064,3,"106"},{5421,3,"107"},
    {5780,3,"108"},{6139,3,"109"},{6498,3,"110"},{6857,3,"111"},
    {7212,3,"98"},{7567,3,"99"},{7921,3,"100"},{8276,3,"101"},
    {8632,3,"102"},{8989,3,"103"},{9179,3,"116"},{9350,2,"90"},
    {9374,2,"93"},{9587,2,"94"},{9971,2,"91"},{10345,2,"92"},
    {16891,2,"95"},{17080,2,"96"},{17269,2,"97"},{17445,2,"95"},
    {17459,2,"96"},{17473,2,"97"},{17486,2,"92"},{18013,2,"91"},
    {18176,2,"91"},{18370,2,"92"},{18768,19,"Child 61\r\n\tChild 60"},{18969,189,""},
    {19176,2,"90"},{19188,2,"94"},{19321,2,"91"},{19477,2,"92"},
    {19616,131,""},{19765,2,"93"},{19911,2,"94"},{19936,2,"90"},
    {20077,2,"95"},{20270,2,"96"},{20463,2,"97"},{20656,3,"98"},
    {20771,3,"99"},{20886,3,"100"},{21000,3,"101"},{21114,3,"102"},
    {21230,3,"103"},{21346,3,"104"},{21461,3,"105"},{21577,3,"106"},
    {21693,3,"107"},{21809,3,"108"},{21925,3,"109"},{22041,3,"110"},
    {22157,3,"111"},{22273,3,"112"},{22388,3,"113"},{22503,3,"114"},
    {22618,3,"115"},{22733,3,"116"},
};
static const SceneExtension jabba_files={
    19188,palace_cover,"jabbaspalace_a.git",395109888,22871,0xb893713cu,
    22547,0x73c0ac54u,jabba_links,sizeof jabba_links/sizeof jabba_links[0]
};


// Reuse the local Sml_Flap_06 definition and the two existing flap meshes.
// The appended Force records occupy indices 54..57 of the 64 available.
static inline bool add_flaps(unsigned char *giz) {
    static const char names[4][16]={"force9","force10","force35","force36"};
    static const float poses[4][6]={
        {11.27759933f, 2.057399988f, 0.3124199808f, 2.600000143f, 0.0f, 1.276771188f},
        {11.30045986f, 2.057399988f, -0.4495799839f, 2.299999952f, 0.0f, 1.851871133f},
        {10.88897991f, 2.461259842f, -0.4267199934f, 0.0f, 0.0f, 3.0f},
        {10.89659977f, 2.461259842f, 0.3581399918f, 0.0f, 0.0f, 2.068347692f},
    };
    if (memcmp(giz+5422,"Sml_Flap_06",12) || giz[3986]!=54) return false;
    memmove(giz+13525+488,giz+13525,46636-13525);
    for (unsigned k=0;k<4;++k) {
        unsigned char *p=giz+13525+k*122;
        memcpy(p,giz+5372,122);
        memcpy(p,names[k],16);
        memcpy(p+16,poses[k],24);
        p[60]=(k==0 || k==3)?'3':'2';
    }
    return true;
}

static inline bool restore_hangar(unsigned char *giz) {
    if (memcmp(giz+4988,"ReopendoorOb2",13) || giz[24]!=32) return false;
    // Restore both complete door cycles, then drop the three Android
    // reopening obstacles. The remaining records retain their indices.
    static const unsigned frames[]={3830,3857,4018,4045,4067,4090,4224,4247,4274,4301};
    for (unsigned i=0;i<sizeof frames/sizeof frames[0];++i) {
        float end=i<2?340.f:430.f;
        memcpy(giz+frames[i],&end,4);
    }
    memmove(giz+4988,giz+5598,20579-5598);
    return true;
}

// Keep the 129 existing flow indices. The replacement actions use the
// same links as the console after mapping those indices by function.
static const ScriptEdit hangar_links[]={
    {371,35,"\tChild 126\r\n"},
    {2822,22,"\tChild 107\r\n"},
    {2930,22,"\tChild 109\r\n"},
    {4288,14,"\tParent 126 0\r\n"},
    {4436,20,""},
    {4486,14,"\tParent 126 0\r\n"},
    {4634,20,""},
    {4699,12,"\tChild 106\r\n"},
    {20887,15,"\tParent 124 0\r\n"},
    {21036,20,""},
    {21087,15,"\tParent 124 0\r\n"},
    {21236,20,""},
    {21454,20,""},
    {21505,15,"\tParent 125 0\r\n"},
    {21654,20,""},
    {21705,15,"\tParent 125 0\r\n"},
    {21854,20,""},
    {22070,20,""},
    {25703,211,
        "FlowBox {\r\n\tBoxID 106\r\n\tParent 8 0\r\n"
        "\tChild 110\r\n\tx 700.000000\r\n\ty 700.000000\r\n"
        "\tName \"Default Action 6\"\r\n\tAction {\r\n\t\tActivateGizmo \"name=obstacle24\" \"type=GizObstacle\" \"FALSE\"\r\n"
        "\t}\r\n}\r\n\r\n"},
    {25914,195,
        "FlowBox {\r\n\tBoxID 107\r\n\tParent -26 0\r\n"
        "\tChild 124\r\n\tx 3100.000000\r\n\ty 600.000000\r\n"
        "\tName \"Default Action 8\"\r\n\tAction {\r\n\t}\r\n"
        "}\r\n\r\n"},
    {26109,211,
        "FlowBox {\r\n\tBoxID 108\r\n\tx 0\r\n"
        "\ty 0\r\n\tName \"Unused 108\"\r\n\tCondition {\r\n"
        "\t\tType Any\r\n\t}\r\n}\r\n"
        "\r\n"},
    {26320,193,
        "FlowBox {\r\n\tBoxID 109\r\n\tParent -27 0\r\n"
        "\tChild 125\r\n\tx 4300.000488\r\n\ty 300.000000\r\n"
        "\tName \"Default Action 10\"\r\n\tAction {\r\n\t}\r\n"
        "}\r\n\r\n"},
    {26513,197,
        "FlowBox {\r\n\tBoxID 110\r\n\tParent 106 0\r\n"
        "\tChild 126\r\n\tx 1200.000000\r\n\ty 1900.000000\r\n"
        "\tName \"Default Condition 10\"\r\n\tCondition {\r\n\t\tType Loop\r\n"
        "\t}\r\n}\r\n\r\n"},
    {27115,191,
        "FlowBox {\r\n\tBoxID 113\r\n\tParent 83 0\r\n"
        "\tChild 124\r\n\tx 3900.000000\r\n\ty 300.000000\r\n"
        "\tName \"Default Action 9\"\r\n\tAction {\r\n\t\tActivateGizmo \"type=GizObstacle\" \"FALSE\" \"name=obstacle25\"\r\n"
        "\t}\r\n}\r\n\r\n"},
    {27306,191,
        "FlowBox {\r\n\tBoxID 114\r\n\tParent 86 0\r\n"
        "\tChild 125\r\n\tx 5100.000488\r\n\ty 0.000000\r\n"
        "\tName \"Default Action 11\"\r\n\tAction {\r\n\t\tActivateGizmo \"type=GizObstacle\" \"FALSE\" \"name=obstacle2\"\r\n"
        "\t}\r\n}\r\n\r\n"},
    {28813,12,""},
    {28984,12,""},
    {29093,161,
        "FlowBox {\r\n\tBoxID 124\r\n\tParent 107 0\r\n"
        "\tParent 113 0\r\n\tChild 81\r\n\tChild 82\r\n"
        "\tx 3100.000000\r\n\ty 400.000000\r\n\tName \"Default Condition 12\"\r\n"
        "\tCondition {\r\n\t\tType Any\r\n\t}\r\n"
        "}\r\n\r\n"},
    {29277,15,"\tParent 109 0\r\n"},
    {29307,12,"\tChild 84\r\n\tChild 85\r\n"},
    {29395,12,"\t\tType Any\r\n"},
    {29454,11,"\tParent -4 0\r\n\tChild 6\r\n\tChild 7\r\n"},
    {29540,13,"\t\tType Any\r\n"},
};

// Keep the two Android meshes. Both contain the whole 64-frame lift.
// A single point and half-unit extents replace the mobile pull volumes.
static inline bool restore_palace_lifts(unsigned char *giz) {
    static const char names[2][16]={"obstacle1","obstacle2"};
    static const float left[]={26.81426239013672f,4.3116302490234375f,-15.77421760559082f};
    const float extent=0.5f,end=64.f;
    if (!giz || memcmp(giz+26,"LLIFT",6) || memcmp(giz+165,"RLIFT",6) ||
        memcmp(giz+102,"gate_lift1a",12) || memcmp(giz+241,"gate_lift2a",12)) return false;
    for (unsigned i=0;i<2;i++) {
        unsigned char *p=giz+26+i*139;
        memcpy(p,names[i],16);
        if (!i) memcpy(p+16,left,12);
        memcpy(p+28,p+16,12);
        memcpy(p+44,&extent,4);
        memcpy(p+52,&extent,4);
        p[62]=0;
        p[70]=2;
        p[71]=0;
        memcpy(p+92,&end,4);
    }
    // Match the window and planter flags before RescueC_Init.
    static const uint16_t targets[]={21631,21776,21931,22086,22241,22396,22551,
                                    22706,22861,23016,23171,23325,23479,23633};
    for (unsigned i=0;i<sizeof targets/sizeof targets[0];i++) giz[targets[i]]&=~2u;
    return true;
}

// Both console releases retain tube1 only. Remove the extra mobile tube
// and its directory length before exposing the matching countdown logic.
static inline bool emperor_tubes(unsigned char *giz) {
    if (!giz || memcmp(giz+51561,"Tube",4) || pack_word(giz+51565)!=82 ||
        pack_word(giz+51573)!=2 || memcmp(giz+51614,"tube2",6)) return false;
    giz[51565]=45;
    giz[51573]=1;
    memmove(giz+51614,giz+51651,52342-51651);
    return true;
}

static const ScriptEdit emperor_timers[]={
    {37900,2,"10"}, {38087,2,"10"}, {38274,2,"10"}, {38462,2,"10"},
    {38652,2,"10"}, {38842,2,"10"}, {39032,2,"10"}, {39224,2,"10"}
};
static const SceneExtension emperor_files={
    52305,emperor_tubes,"emperorfight_a.git",377544192,49133,
    0xb45cfc8au,49133,0xe30387d4u,
    emperor_timers,sizeof emperor_timers/sizeof emperor_timers[0]
};

// The original bridge_2b animation has all 64 frames. Keep the first
// zip-up and move the following sections over the two mobile shortcuts.
static inline bool restore_bonus_bridge(unsigned char *giz) {
    if (!giz || memcmp(giz+127,"bridge_2b",10) || giz[143]!=8 ||
        memcmp(giz+13062,"ZipUp",5) || pack_word(giz+13067)!=194 ||
        pack_word(giz+13075)!=3 || memcmp(giz+13079,"zipup1",7) ||
        memcmp(giz+13141,"zipup2",7) || memcmp(giz+13203,"zipup3",7)) return false;
    giz[143]=128;
    giz[13067]=70;
    giz[13075]=1;
    memmove(giz+13141,giz+13265,13569-13265);
    return true;
}

static const ScriptEdit bonus_bridge_links[]={
    {214,1,"3"},
    {363,1,"3"},
    {539,1,"3"},
    {659,166,""},
    {843,1,"3"},
    {882,10,""},
};
static const SceneExtension bonus_bridge_files={
    13445,restore_bonus_bridge,"nb_kashyyyk_a.git",437772800,988,0x64ef782fu,
    812,0x987ac81au,bonus_bridge_links,sizeof bonus_bridge_links/sizeof bonus_bridge_links[0]
};

static const ScriptEdit palace_links[]={
    {297,19,"Child 39\r\n\tChild 38"},
    {1643,5,"obstacle1"},
    {1708,5,"obstacle1"},
    {2165,5,"obstacle2"},
    {2230,5,"obstacle2"},
};
static const SceneExtension palace_lifts={
    27790,restore_palace_lifts,"rescue_c.git",66674688,9471,0x0053a7bbu,
    9487,0xaf5334f7u,palace_links,sizeof palace_links/sizeof palace_links[0]
};

#include "temple_scene.h"

// Bypass the additional obstacle and renumber the six affected flow boxes.
static const ScriptEdit temple_links[]={
    {2551,2,"26"},
    {5575,2,"9"},
    {7384,2,"52"},
    {7577,2,"54"},
    {7743,2,"54"},
    {7898,2,"54"},
    {7911,2,"53"},
    {8088,2,"54"},
    {8101,2,"53"},
    {8278,2,"53"},
    {9037,2,"55"},
    {9214,2,"55"},
    {9391,2,"55"},
    {9885,2,"53"},
    {10194,2,"55"},
    {10388,193,""},
    {10599,2,"52"},
    {10624,2,"56"},
    {10788,2,"53"},
    {10956,2,"54"},
    {11140,2,"55"},
    {11311,2,"56"},
    {11323,2,"52"},
};
static const SceneExtension temple_files={
    22277,restore_temple,"temple_c.git",217696256,11459,0x4a8f9401u,
    11265,0x38f6c1b9u,temple_links,sizeof temple_links/sizeof temple_links[0]
};

static const SceneExtension hangar_files={
    19969,restore_hangar,"deathstarescape_c.git",256763648,29987,0x51b1bcd7u,
    29468,0xf6bc4f0du,hangar_links,sizeof hangar_links/sizeof hangar_links[0]
};
static const SceneExtension tower_files={
    10839,NULL,"vader_c.git",224363008,3207,0xeb183f19u,2724,0xb71533cau,
    (const ScriptEdit[]){{186,14,""},{2738,469,""}},2
};
static const SceneExtension pit_files={.giz_size=47124,.adjust=add_flaps};

static const SceneExtension city_files={
    .giz_size=72785,.flow="lego_city.git",.offset=16045568,.source_size=66735,
    .source_hash=0x206364b2u,.flow_size=61800,.flow_hash=0x3683498au
};

// These scenes retain the existing obstacle and AI handlers. Edit only
// the event file when the entire supported input matches.
static const SceneExtension standalone_flows[]={
    {.flow="kashyyyk_c.git",.offset=208247040,.source_size=5591,.source_hash=0x6f82feebu,
     .flow_size=5590,.flow_hash=0x782606f1u,.edits=(const ScriptEdit[]){{4915,2,"3"}},.count=1},
    {.flow="tatooine_c.git",.offset=289158656,.source_size=23276,.source_hash=0xd3e81c20u,
     .flow_size=23258,.flow_hash=0x75e5120au,.edits=(const ScriptEdit[]){{20254,18,""}},.count=1},
    {.flow="blockaderunner_b.git",.offset=227897344,.source_size=72898,.source_hash=0x72b2e775u,
     .flow_size=72478,.flow_hash=0x7cc3757fu,.edits=(const ScriptEdit[]){
        {13248,20,""},{13475,20,""},{13702,20,""},{13929,20,""},{14168,20,""},
        {14395,20,""},{14622,20,""},{14849,20,""},{15076,20,""},{15315,20,""},
        {54339,20,""},{54550,20,""},{54761,20,""},{54978,20,""},{55187,20,""},
        {55408,20,""},{55629,20,""},{55838,20,""},{56634,20,""},{56857,20,""},
        {57080,20,""}},.count=21}
};
enum { STANDALONE_FLOWS=sizeof standalone_flows/sizeof standalone_flows[0] };

static inline bool read_scene_flow(FILE *f,const SceneExtension *e,char *out) {
    if (!e || !e->flow) return true;
    char *src=malloc(e->source_size);
    bool ok=src && !fseek(f,e->offset,SEEK_SET) &&
        fread(src,1,e->source_size,f)==e->source_size &&
        script_signature(src,e->source_size)==e->source_hash &&
        (e==&city_files ? city_flow(out,e->flow_size,src,e->source_size) :
         expand_into(out,e->flow_size,src,e->source_size,e->edits,e->count)) &&
        script_signature(out,e->flow_size)==e->flow_hash;
    free(src);
    return ok;
}
