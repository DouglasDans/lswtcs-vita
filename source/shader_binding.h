#pragma once
#include "utils/shader_source.h"

static int (*shader_file_size)(int);
static uintptr_t shader_base;

static __attribute__((noinline)) int shader_source_size(int file) {
    int bytes=shader_file_size(file);
    uintptr_t site=(uintptr_t)__builtin_return_address(0)-shader_base;
    shader_prepare_text((char *)(shader_base+0x133b3d8),site,bytes);
    return bytes;
}

static void install_shader_source(so_module *module) {
    uintptr_t base=module->text_base;
    uintptr_t size=so_symbol(module,"NuFileOpenSize");
    uintptr_t *slot=hud_slot(module,size);
    if (!base || !slot || size!=base+0x59c2c0 ||
        so_symbol(module,"_Z16LoadShaderSourcePPcPijb")!=base+0x5bf0bc ||
        *(const uint32_t *)(base+0x5bf14c)!=0xebee779bu ||
        *(const uint32_t *)(base+0x5bf160)!=0xe08f6006u ||
        *(const uint32_t *)(base+0x5bf168)!=0xebee662du ||
        *(const uint32_t *)(base+0x5bf218)!=0xe7c61000u ||
        *(const uint32_t *)(base+0x5bf250)!=0x00d7c270u) return;
    shader_base=base;
    shader_file_size=(int (*)(int))size;
    *slot=(uintptr_t)shader_source_size;
}
