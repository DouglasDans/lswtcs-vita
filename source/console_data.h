#pragma once
#include "console_values.h"
#include "encounters.h"
#include "rescue_path.h"
#include "loose_route.h"
#include "hoth_waves.h"
#include "hoth_actors.h"
#include "bonus_progress.h"
#include "vader_route.h"
#include "scene_routes.h"
#include "object_files.h"
#include "bonus_bridge.h"
#include "static_terrain.h"
#include "bridge_route.h"
#include "lift_route.h"

static bool hoth_ready;
static uintptr_t bridge_terrain_site;
static void (*scene_observer)(const char *);

typedef unsigned char *(*PackLoad)(const char *, void *, uintptr_t, int);
static PackLoad native_load_pack;
static uintptr_t ai_loader_base;
static unsigned char *scene_buffer;
static const unsigned *scene_cursor;
static int (*scene_open_native)(const char *,int);
static _Thread_local VaderRoute vader_state;

static int (*scene_file_native)(const char *,int);
static MaulOpen scene_borrow;
static MaulClose scene_release;
static MaulData maul_data;
static atomic_uint maul_status;
static _Thread_local MaulSession maul_session;
static _Thread_local bool loading_obstacles;

// Lifetime matches the borrowed NuMemFile data. Allocate once per visited
// scene. The pending pair is valid only on its loading thread.
static _Atomic(unsigned char *) scene_cache[SCENE_COUNT];
static _Atomic(unsigned char *) object_cache[OBJECT_FILE_COUNT];
static _Thread_local const SceneRoute *pending_route;
static _Thread_local MaulSession linked_session;

static int borrow_scene(const SceneRoute *r,const ObjectFile *objects) {
    // Keep the original shortcuts unless the moving terrain reader is installed.
    if (r && r->extension==&bonus_bridge_files && !bridge_terrain_site) return 0;
    // A standalone object file does not set pending_route.
    _Atomic(unsigned char *) *slot=r?&scene_cache[r-scene_routes]:&object_cache[objects-object_files];
    unsigned char *data=atomic_load(slot);
    if (!data) {
        data=r?scene_prepare(r,DATA_PATH "Levels.dat"):read_objects(objects,DATA_PATH "Levels.dat");
        if (!data) return 0;
        unsigned char *previous=NULL;
        if (!atomic_compare_exchange_strong(slot,&previous,data)) {
            free(data);
            data=previous;
        }
    }
    if (!r) return scene_borrow(data,object_bytes(objects),0);
    const SceneExtension *e=r->extension;
    unsigned char *giz=data+r->bytes;
    int file=e && e->flow?
        open_scene_pair(&linked_session,giz+e->giz_size,e->flow_size,
                        giz,e->giz_size,scene_borrow,scene_release):
        scene_borrow(giz,e?e->giz_size:r->giz_bytes,0);
    if (file && (r->bytes || (e && e->flow))) {
        pending_route=r;
        if (!r->bytes) linked_session.applied=true;
    }
    return file;
}

static LiftData lift_data;
static _Thread_local MaulSession lift_session;
static BridgeData bridge_data;
static _Thread_local MaulSession bridge_session;

static bool lift_ready(void) {
    static atomic_uint status;
    unsigned state=0;
    if (atomic_compare_exchange_strong(&status,&state,1)) {
        state=lift_prepare(&lift_data,DATA_PATH "Levels.dat")?2:0;
        atomic_store(&status,state);
    }
    return state==2;
}

static bool bridge_ready(void) {
    static atomic_uint status;
    unsigned state=0;
    if (atomic_compare_exchange_strong(&status,&state,1)) {
        state=bridge_prepare(&bridge_data,DATA_PATH "Levels.dat")?2:0;
        atomic_store(&status,state);
    }
    return state==2;
}

static bool maul_ready(void) {
    unsigned state=0;
    if (atomic_compare_exchange_strong(&maul_status,&state,1)) {
        state=maul_prepare(&maul_data,DATA_PATH "Levels.dat")?2:0;
        atomic_store(&maul_status,state);
    }
    return state==2;
}

static int borrow_flow(const char *name) {
    static _Atomic(char *) cache[STANDALONE_FLOWS];
    for (unsigned i=0;i<STANDALONE_FLOWS;i++) {
        const SceneExtension *e=standalone_flows+i;
        if (!maul_name(name,e->flow)) continue;
        char *data=atomic_load(&cache[i]);
        if (!data) {
            FILE *f=fopen(DATA_PATH "Levels.dat","rb");
            if (!f) return 0;
            data=malloc(e->flow_size);
            bool ok=data && read_scene_flow(f,e,data);
            fclose(f);
            if (!ok) { free(data); return 0; }
            char *previous=NULL;
            if (!atomic_compare_exchange_strong(cache+i,&previous,data)) {
                free(data);
                data=previous;
            }
        }
        return scene_borrow(data,e->flow_size,0);
    }
    return 0;
}

static __attribute__((noinline)) int scene_file(const char *name,int mode) {
    uintptr_t site=(uintptr_t)__builtin_return_address(0)-ai_loader_base;
    if (mode==0 && site==0x354578 && loading_obstacles) {
        const SceneRoute *r=scene_by_name(name);
        const ObjectFile *objects=r?NULL:object_file(name);
        int file=(r || objects)?borrow_scene(r,objects):0;
        if (!r && maul_name(name,"emperorfight_b.giz") && lift_ready())
            file=open_scene_pair(&lift_session,lift_data.flow,LIFT_FLOW,
                                 lift_data.giz,LIFT_GIZ,scene_borrow,scene_release);
        if (!r && maul_name(name,"deathstarescape_b.giz") && bridge_ready())
            file=open_scene_pair(&bridge_session,bridge_data.flow,BRIDGE_FLOW,
                                 bridge_data.giz,BRIDGE_GIZ,scene_borrow,scene_release);
        if (!r && maul_name(name,"maul_b.giz") && maul_ready())
            file=maul_start(&maul_session,&maul_data,scene_borrow,scene_release);
        if (file) return file;
    }
    if (mode==0 && site==0x4c0a6c) {
        if (linked_session.flow && pending_route && pending_route->extension) {
            int linked=take_scene_flow(&linked_session,name,pending_route->extension->flow);
            if (linked) {
                pending_route=NULL;
                return linked;
            }
        }
        int file=maul_take(&maul_session,name);
        if (!file) file=take_scene_flow(&lift_session,name,"emperorfight_b.git");
        if (!file) file=take_scene_flow(&bridge_session,name,"deathstarescape_b.git");
        if (!file) file=borrow_flow(name);
        if (file) return file;
    }
    return scene_file_native(name,mode);
}

static void install_maul_files(so_module *module) {
    uintptr_t base=module->text_base;
    uintptr_t open=so_symbol(module,"NuFileOpen");
    uintptr_t *slot=hud_slot(module,open);
    uintptr_t mem=so_symbol(module,"NuMemFileOpen");
    uintptr_t close=so_symbol(module,"NuFileClose");
    if (!slot || open!=base+0x59cd88 || mem!=base+0x59cfcc || close!=base+0x59ce10 ||
        *(const uint32_t *)(base+0x354574)!=0xebf81088 ||
        *(const uint32_t *)(base+0x4c0a68)!=0xebf25f4b ||
        *(const uint32_t *)(base+0x1a608c)!=0xebfeac85 ||
        *(const uint32_t *)(base+0x1a64a4)!=0xebfeabcd ||
        *(const uint32_t *)(base+0x1a6718)!=0xebfeab60) return;
    scene_borrow=(MaulOpen)mem;
    scene_release=(MaulClose)close;
    scene_file_native=(void *)open;
    *slot=(uintptr_t)scene_file;
}

// WorldInfo_Load opens the gizmo file before loading the AI package.
// A new scene invalidates a previous pairing even if its open fails.
static __attribute__((noinline)) int scene_open(const char *name,int mode) {
    uintptr_t site=(uintptr_t)__builtin_return_address(0)-ai_loader_base;
    if (site!=0x4be2a0) return scene_open_native(name,mode);
    maul_reset(&maul_session,scene_release);
    maul_reset(&bridge_session,scene_release);
    maul_reset(&lift_session,scene_release);
    maul_reset(&linked_session,scene_release);
    pending_route=NULL;
    loading_obstacles=mode==0;
    int result=scene_open_native(name,mode);
    loading_obstacles=false;
    if (result && mode==0 && scene_observer) scene_observer(name);
    vader_state.ready=false;
    if (!result) {
        pending_route=NULL;
        maul_reset(&linked_session,scene_release);
        maul_reset(&maul_session,scene_release);
        maul_reset(&bridge_session,scene_release);
        maul_reset(&lift_session,scene_release);
    }
    else if (mode==0 && !*scene_cursor && !maul_session.flow && !bridge_session.flow && !lift_session.flow && !pending_route)
        vader_prepare(&vader_state,scene_buffer,DATA_PATH "Levels.dat");
    return result;
}

static __attribute__((noinline)) unsigned char *load_path_pack(
        const char *name, void *cursor, uintptr_t limit, int alignment) {
    uintptr_t site=(uintptr_t)__builtin_return_address(0)-ai_loader_base;
    unsigned char *pack=native_load_pack(name,cursor,limit,alignment);
    if ((site==0x3af8f8 || site==0x3b1758) && pack && alignment==16 &&
        limit>(uintptr_t)pack) {
        size_t available=limit-(uintptr_t)pack;
        unsigned char *joined=grievous_pack(pack,available,DATA_PATH "Levels.dat");
        if (joined) return joined;
        if (bridge_session.flow) {
            unsigned char *bridge=bridge_pack(&bridge_session,&bridge_data,pack,available);
            if (bridge) return bridge;
        }
        const SceneRoute *r=available>=24?scene_by_size(pack_word(pack+8)):NULL;
        if (r) {
            if (scene_apply(pending_route,r,atomic_load(&scene_cache[r-scene_routes]),pack,available)) {
                if (linked_session.flow) linked_session.applied=true;
                else pending_route=NULL;
            }
        } else if (available>=24 && pack_word(pack+8)==sizeof vader_state.pack) {
            vader_apply(&vader_state,pack,available);
        } else if (available>=24 && pack_word(pack+8)==sizeof lift_data.pack) {
            lift_apply(&lift_session,&lift_data,pack,available);
        } else if (available>=24 && pack_word(pack+8)==sizeof maul_data.pack) {
            maul_apply(&maul_session,&maul_data,pack,available);
        } else if (!rescue_path(pack,available) && !hoth_actor_pack(pack,available,hoth_ready))
            route_pack(pack,available);
    }
    return pack;
}

typedef int (*PackItemInfo)(unsigned char *, unsigned, char **, unsigned *);
static PackItemInfo original_item_info;
static _Thread_local const char *palace_list;

static int console_item_info(unsigned char *pack, unsigned id, char **data, unsigned *size) {
    int ok = original_item_info(pack,id,data,size);
    if (ok && data && size) {
        palace_list=palace_hint_present(pack,id,*data,*size)?*data:NULL;
        console_level_entry(pack,id,*data,*size);
        // Keep the original CamCutLow states if the native selector
        // cannot be redirected along with the Hoth E wave sizes.
        if (hoth_ready || !pack || pack_word(pack+8)!=22897 || id!=9 || *size!=3354)
            match_encounter(pack,id,*data,*size);
    }
    return ok;
}

// Level_LoadConfigFile also reads directly into a 64 KiB buffer. Its
// downstream memory parsers no longer have the original path or file size.
static int (*native_level_buffer)(const char *,char *,int);
static uintptr_t level_buffer_site;
static __attribute__((noinline)) int level_buffer(const char *path,char *data,int capacity) {
    int n=native_level_buffer(path,data,capacity);
    uintptr_t caller=(uintptr_t)__builtin_return_address(0);
    if (caller==bridge_terrain_site && capacity==0x7fffffff &&
        ((n==RESCUE_TERRAIN_SIZE && maul_name(path,"rescue_c.ter")) ||
         (n==KAMINO_TERRAIN_SIZE && maul_name(path,"kamino_a.ter"))))
        return (int)console_terrain((unsigned char *)data,n);
    if (n==BONUS_TERRAIN_SIZE && caller==bridge_terrain_site &&
        capacity==0x7fffffff && maul_name(path,"nb_kashyyyk_a.ter"))
        bridge_terrain((unsigned char *)data,n);
    if (caller==level_buffer_site && capacity==65536 &&
        n>0 && n<capacity && data && path && memchr(path,0,128) &&
        (value_profile(path,n) || camera_profile(path,n) || n==16553))
        console_text(path,n,data,n);
    return n;
}

typedef unsigned char *(*AreaList)(const char *,void *,void *,int,int *);
static AreaList native_area_list;
static unsigned char *console_areas(const char *name,void *cursor,void *end,int limit,int *count) {
    unsigned char *data=native_area_list(name,cursor,end,limit,count);
    if (name && count && limit==72 && scene_path(name,"levels/areas.txt"))
        optional_trials(data,*count);
    return data;
}

static void install_console_data(so_module *module) {
    hoth_ready=install_hoth_waves(module);
    uintptr_t load=so_symbol(module,"NuFilePakLoad");
    uintptr_t *load_slot=hud_slot(module,load);
    uintptr_t base=module->text_base;
    uintptr_t list=so_symbol(module,"_Z19Areas_ConfigureListPcP9variptr_uS1_iPi");
    uintptr_t *list_slot=hud_slot(module,list);
    if (list_slot && list==base+0x488944 && (uintptr_t)list_slot==base+0x640b54 &&
        *(const uint32_t *)(base+0x232e0c)==0xebfc81a1 &&
        !memcmp((const void *)(base+TRIAL_SITE),trial_status,sizeof trial_status)) {
        native_area_list=(AreaList)list;
        *list_slot=(uintptr_t)console_areas;
    }
    uintptr_t buffer=so_symbol(module,"NuFileLoadBuffer");
    uintptr_t *buffer_slot=hud_slot(module,buffer);
    if (buffer_slot && buffer==base+0x59e748 &&
        *(const uint32_t *)(base+0x4874e4)==0xe3a02801 &&
        *(const uint32_t *)(base+0x4874f8)==0xebf34372 &&
        *(const uint32_t *)(base+0x487510)==0xe7c17000) {
        native_level_buffer=(void *)buffer;
        level_buffer_site=base+0x4874fc;
        if (*(const uint32_t *)(base+0x311b48)==0xe3e02102 &&
            *(const uint32_t *)(base+0x311b4c)==0xebf919dd)
            bridge_terrain_site=base+0x311b50;
        *buffer_slot=(uintptr_t)level_buffer;
    }
    if (load_slot && load==base+0x5a2c34 &&
        *(const uint32_t *)(base+0x3af8f4)==0xebf6a9de &&
        *(const uint32_t *)(base+0x3b1754)==0xebf6a246) {
        ai_loader_base=base;
        native_load_pack=(PackLoad)load;
        *load_slot=(uintptr_t)load_path_pack;
        uintptr_t open=so_symbol(module,"EdFileOpen");
        uintptr_t *slot=hud_slot(module,open);
        scene_buffer=(void *)so_symbol(module,"edfile_buffer");
        scene_cursor=(void *)so_symbol(module,"edfile_buffer_pointer");
        if (slot && open==base+0x3543ec && (uintptr_t)scene_buffer==base+0x713800 &&
            (uintptr_t)scene_cursor==base+0x71480c &&
            *(const uint32_t *)(base+0x4be29c)==0xebf25921) {
            install_maul_files(module);
            scene_open_native=(void *)open;
            *slot=(uintptr_t)scene_open;
        }
    }
    uintptr_t item = so_symbol(module, "NuFilePakGetItemInfo");
    uintptr_t *slot = hud_slot(module,item);
    if (slot && item == module->text_base + 0x5a30e0) {
        original_item_info = (PackItemInfo)item;
        *slot = (uintptr_t)console_item_info;
    }
    // The gamepad connection remains authoritative for gameplay and saves.
    // Use the non-touch input and menu paths, including save-slot navigation.
    int *touch = (void *)so_symbol(module,"enable_touch_controls");
    if (touch && (uintptr_t)touch == module->text_base+0x6687bc && *touch==1)
        *touch=0;
}
