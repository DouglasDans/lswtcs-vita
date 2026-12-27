#pragma once
#include "frame_context.h"

uint32_t phase_begin(void);
void phase_end(uint32_t start,unsigned phase);

// NuMain calls these six functions once per relevant pass. Keep the two
// original argument shapes and never sample from inside the entity loops.
static void (*update_objects_native)(void *);
static void (*update_level_native)(void *);
static void (*stream_level_native)(void *);
static void (*prepare_objects_native)(void);
static void (*draw_objects_native)(void);
static void (*draw_scene_native)(void *);

static void phase_objects(void *world) {
    uint32_t start=phase_begin();
    update_objects_native(world);
    phase_end(start,PHASE_OBJECTS);
}
static void phase_level(void *world) {
    uint32_t start=phase_begin();
    update_level_native(world);
    phase_end(start,PHASE_LEVEL);
}
static void phase_stream(void *world) {
    uint32_t start=phase_begin();
    stream_level_native(world);
    phase_end(start,PHASE_STREAM);
}
static void phase_prepare(void) {
    uint32_t start=phase_begin();
    prepare_objects_native();
    phase_end(start,PHASE_PREPARE);
}
static void phase_draw(void) {
    uint32_t start=phase_begin();
    draw_objects_native();
    phase_end(start,PHASE_DRAW);
}
static void phase_scene(void *world) {
    uint32_t start=phase_begin();
    draw_scene_native(world);
    phase_end(start,PHASE_SCENE);
}

static bool install_frame_phases(so_module *module) {
    static const struct {
        const char *name;
        uintptr_t entry,slot,site,instruction,wrapper;
    } calls[]={
        {"_Z17UpdateGameObjectsP11WORLDINFO_s",0x1ad634,0x63f4ac,0x178318,0xebff5b60,(uintptr_t)phase_objects},
        {"_Z12Level_UpdateP11WORLDINFO_s",0x4875bc,0x63f4c8,0x178398,0xebff5b55,(uintptr_t)phase_level},
        {"_Z21LevelStreaming_UpdateP11WORLDINFO_s",0x485084,0x63f528,0x1788fc,0xebff5a44,(uintptr_t)phase_stream},
        {"_Z22DrawGameObjectsProcessv",0x1845b0,0x63f55c,0x178e00,0xebff592a,(uintptr_t)phase_prepare},
        {"_Z15DrawGameObjectsv",0x187f98,0x63f580,0x178f90,0xebff58e1,(uintptr_t)phase_draw},
        {"_Z19WorldInfo_DrawSceneP11WORLDINFO_s",0x484c90,0x63f58c,0x1790ac,0xebff58a3,(uintptr_t)phase_scene}
    };
    uintptr_t base=module->text_base;
    if (!base) return false;
    for (unsigned i=0;i<sizeof calls/sizeof calls[0];i++) {
        uintptr_t entry=so_symbol(module,calls[i].name);
        if (entry!=base+calls[i].entry || (uintptr_t)hud_slot(module,entry)!=base+calls[i].slot ||
            *(uintptr_t *)(base+calls[i].slot)!=entry ||
            *(uint32_t *)(base+calls[i].site)!=calls[i].instruction) return false;
    }
    update_objects_native=(void *)(base+calls[0].entry);
    update_level_native=(void *)(base+calls[1].entry);
    stream_level_native=(void *)(base+calls[2].entry);
    prepare_objects_native=(void *)(base+calls[3].entry);
    draw_objects_native=(void *)(base+calls[4].entry);
    draw_scene_native=(void *)(base+calls[5].entry);
    for (unsigned i=0;i<sizeof calls/sizeof calls[0];i++)
        *(uintptr_t *)(base+calls[i].slot)=calls[i].wrapper;
    return true;
}
