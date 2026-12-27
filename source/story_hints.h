#pragma once
#include "expanded_scripts.h"

// NuMemFileOpen borrows the data until close. All supplemental buffers
// have static storage and are used only by the read-only script path.
typedef int (*StoryMemOpen)(const void *, int, int);
typedef void *(*StoryCreate)(const char *);
typedef void *(*StoryCreateMem)(const char *, const void *, int);
static StoryMemOpen story_open_native;
static StoryCreate story_create_native;
static StoryCreateMem story_create_memory;
static uintptr_t story_list_caller, story_script_caller, packed_script_caller;

static __attribute__((noinline)) int story_open(const void *data, int bytes, int mode) {
    uintptr_t caller=(uintptr_t)__builtin_return_address(0);
    if (mode==0 && bytes>0 && caller==packed_script_caller) {
        StoryData script=expanded_script(data,(unsigned)bytes);
        if (script.bytes) {
            int file=story_open_native(script.bytes,(int)script.length,mode);
            if (file) return file;
        }
    }
    if (mode == 0 && bytes > 0 && caller == story_list_caller) {
        bool embedded=palace_list && data==palace_list && bytes==41;
        palace_list=NULL;
        if (embedded) return story_open_native(data,bytes,mode);
        StoryData list = story_list(data, (size_t)bytes);
        if (list.bytes) return story_open_native(list.bytes, (int)list.length, mode);
    }
    return story_open_native(data, bytes, mode);
}

static __attribute__((noinline)) void *story_create(const char *path) {
    if ((uintptr_t)__builtin_return_address(0) == story_script_caller) {
        StoryData script = story_script(path);
        if (script.bytes) {
            void *parser = story_create_memory(path, script.bytes, (int)script.length);
            if (parser) return parser;
        }
    }
    return story_create_native(path);
}

static void install_story_hints(so_module *module) {
    uintptr_t mem = so_symbol(module, "NuMemFileOpen");
    uintptr_t create = so_symbol(module, "NuFParCreate");
    uintptr_t from_memory = so_symbol(module, "NuFParCreateMem");
    uintptr_t load_list = so_symbol(module, "AIScriptLoadAllPakFile");
    uintptr_t parse = so_symbol(module, "_Z24AIScriptOpenPakFileParsePP10AISCRIPT_sPvPcS3_P9variptr_uS5_");
    uintptr_t *mem_slot = hud_slot(module, mem);
    uintptr_t *create_slot = hud_slot(module, create);
    if (!mem_slot || !create_slot || !from_memory ||
        load_list != module->text_base + 0x3a2804 ||
        parse != module->text_base + 0x3a2550) return;

    // AIScriptLoadAllPakFile reads the manifest via NuMemFileOpen.
    // AIScriptOpenPakFileParse falls back to NuFParCreate for missing entries.
    if (*(const uint32_t *)(parse+0xb4)==0xebf6d90f)
        packed_script_caller=parse+0xb8;
    story_list_caller = load_list + 0x9c;
    story_script_caller = parse + 0xdc;
    story_open_native = (StoryMemOpen)mem;
    story_create_native = (StoryCreate)create;
    story_create_memory = (StoryCreateMem)from_memory;
    *create_slot = (uintptr_t)story_create;
    *mem_slot = (uintptr_t)story_open;
}
