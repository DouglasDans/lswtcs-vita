/*
 * Copyright (C) 2021      Andy Nguyen
 * Copyright (C) 2021      Rinnegatamante
 * Copyright (C) 2022-2023 Volodymyr Atamanenko
 * Copyright (C) 2024      Jan Smialkowski
 *
 * This software may be modified and distributed under the terms
 * of the MIT license. See the LICENSE file for details.
 */

#include "utils/glutil.h"

#include <reimpl/gl.h>

#include "utils/utils.h"
#include "utils/dialog.h"
#include "utils/logger.h"

#include <stdio.h>
#include <malloc.h>
#include <stdatomic.h>
#include "frame_context.h"
#ifdef USE_GXP_SHADERS
#include <psp2/io/stat.h>
#include <xxhash/xxhash.h>
#include "shader_bank.h"
#include "shader_alias.h"
#include "cg_runtime.h"

static ShaderBank programs;
static atomic_uint bank_hits, bank_misses;

static void load_program_bank(void) {
    const char *path="app0:gxp/programs.bin";
    SceIoStat st;
    if (programs.data || sceIoGetstat(path,&st)<0 || st.st_size<16 || st.st_size>512*1024) return;
    uint8_t *data=NULL;
    size_t size=0;
    if (file_load(path,&data,&size) && !shader_open(&programs,data,size)) free(data);
}
#endif
#include <string.h>

_Thread_local _egl_context* current_context = NULL;

// Helpers for our handling of shaders
_Thread_local GLboolean skip_next_compile = GL_FALSE;
_Thread_local char next_shader_fname[256];

void load_shader(GLuint shader, const char * string, size_t length);

void glCompileShader_soloader(GLuint shader) {
#ifdef DEBUG_OPENGL
    sceClibPrintf("[gl_dbg] glCompileShader<%p>(shader: %i)\n", __builtin_return_address(0), shader);
#endif

#ifndef USE_GXP_SHADERS
    if (!skip_next_compile) {
        glCompileShader(shader);
#ifdef DUMP_COMPILED_SHADERS
        void *bin = vglMalloc(32 * 1024);
        GLsizei len;
        vglGetShaderBinary(shader, 32 * 1024, &len, bin);
        file_save(next_shader_fname, bin, len);
        vglFree(bin);
#endif
    }
    skip_next_compile = GL_FALSE;
#endif
}

void glShaderSource_soloader(GLuint handle, GLsizei count, const GLchar *const *string, const GLint *length) {
#ifdef DEBUG_OPENGL
    sceClibPrintf("[gl_dbg] glShaderSource<%p>(shader: %i, count: %i, string: %p, length: %p)\n", __builtin_return_address(0), handle, count, string, length);
#endif
#ifdef USE_GXP_SHADERS
    // The GXP lookup consumes the input synchronously and accepts an
    // explicit byte count. A single valid string needs no temporary copy.
    if (count==1 && string && *string) {
        size_t bytes=length && *length>=0?(size_t)*length:strlen(*string);
        if (bytes && bytes<=INT32_MAX) {
            load_shader(handle,*string,bytes);
            return;
        }
    }
#endif
    size_t total_length = 0;
    char *str = join_sources(count, string, length, &total_length);
    if (!str) {
        l_error("Invalid or empty shader source.");
        skip_next_compile = GL_TRUE;
        return;
    }
    load_shader(handle, str, total_length);

    free(str);
}

void gl_preload() {
    if (!file_exists("ur0:/data/libshacccg.suprx")
        && !file_exists("ur0:/data/external/libshacccg.suprx")) {
        fatal_error("Error: libshacccg.suprx is not installed. "
                    "Google \"ShaRKBR33D\" for quick installation.");
        }

#ifdef USE_GXP_SHADERS
    load_program_bank();
#endif

#ifdef USE_GLSL_SHADERS
    vglSetSemanticBindingMode(VGL_MODE_POSTPONED);
#endif
}

#if defined(USE_GLSL_SHADERS) && defined(DUMP_COMPILED_SHADERS)
void load_shader(GLuint shader, const char * string, size_t length) {
    char* xxh_name = str_xxhsum(string, length);

    char gxp_path[256];
    snprintf(gxp_path, sizeof(gxp_path), DATA_PATH"gxp/%c/%s.gxp", xxh_name[0], xxh_name);

    if (file_exists(gxp_path)) {
        uint8_t *buffer;
        size_t size;

        if (!file_load(gxp_path, &buffer, &size) || !valid_gxp(buffer, size)) {
            free(buffer);
            free(xxh_name);
            return;
        }
        glShaderBinary(1, &shader, 0, buffer, (int32_t) size);

        free(buffer);
        skip_next_compile = GL_TRUE;
    } else {
        glShaderSource(shader, 1, &string, &length);
        strcpy(next_shader_fname, gxp_path);
    }

    free(xxh_name);
}
#elif defined(USE_GLSL_SHADERS)
void load_shader(GLuint shader, const char * string, size_t length) {
    glShaderSource(shader, 1, &string, &length);
}
#elif defined(USE_CG_SHADERS) && defined(DUMP_COMPILED_SHADERS)
void load_shader(GLuint shader, const char * string, size_t length) {
    char* xxh_name = str_xxhsum(string, length);

    char gxp_path[256];
    char cg_path[256];
    snprintf(gxp_path, sizeof(gxp_path), DATA_PATH"gxp/%c/%s.gxp", xxh_name[0], xxh_name);
    snprintf(cg_path, sizeof(cg_path), DATA_PATH"cg/%c/%s.cg", xxh_name[0], xxh_name);

    if (file_exists(gxp_path)) {
        uint8_t *buffer;
        size_t size;

        if (!file_load(gxp_path, &buffer, &size) || !valid_gxp(buffer, size)) {
            free(buffer);
            free(xxh_name);
            return;
        }
        glShaderBinary(1, &shader, 0, buffer, (int32_t) size);

        free(buffer);
        skip_next_compile = GL_TRUE;
    } else if (file_exists(cg_path)) {
        char *buffer;
        size_t size;

        if (!file_load(cg_path, (uint8_t **) &buffer, &size)) {
            free(xxh_name);
            return;
        }
        const char *source = buffer;
        GLint len = (GLint)size;
        glShaderSource(shader, 1, &source, &len);
        strcpy(next_shader_fname, gxp_path);

        free(buffer);
        skip_next_compile = GL_FALSE;
    } else {
        l_warn("Encountered an untranslated shader %s, saving GLSL "
               "and using a dummy shader.", xxh_name);

        char glsl_path[256];
        snprintf(glsl_path, sizeof(glsl_path), DATA_PATH"glsl/%c/%s.glsl", xxh_name[0], xxh_name);
        file_mkpath(glsl_path, 0777);
        file_save(glsl_path, (const uint8_t *) string, length);

        if (strstr(string, "gl_FragColor")) {
            const char *dummy_shader = "float4 main() { return float4(1.0,1.0,1.0,1.0); }";
            int32_t dummy_shader_len = (int32_t) strlen(dummy_shader);
            glShaderSource(shader, 1, &dummy_shader, &dummy_shader_len);
        } else {
            const char *dummy_shader = "void main(float4 out gl_Position : POSITION ) { gl_Position = float4(1.0,1.0,1.0,1.0); }";
            int32_t dummy_shader_len = (int32_t) strlen(dummy_shader);
            glShaderSource(shader, 1, &dummy_shader, &dummy_shader_len);
        }

        skip_next_compile = GL_FALSE;
    }

    free(xxh_name);
}
#elif defined(USE_GXP_SHADERS)
static bool submit_gxp(GLuint shader, const char *path) {
    uint8_t *buffer = NULL;
    size_t size = 0;
    if (!file_load(path, &buffer, &size)) return false;
    bool ok = valid_gxp(buffer, size);
    if (ok) glShaderBinary(1, &shader, 0, buffer, (int32_t)size);
    free(buffer);
    return ok;
}

void load_shader(GLuint shader, const char *string, size_t length) {
    if (!shader) return;
    uint64_t key=XXH3_64bits(string,length);
    ShaderEntry entry=shader_lookup(&programs,key);
    if (!entry.data) {
        uint64_t matched=shader_program_key(key,length);
        if (matched!=key) {
            key=matched;
            entry=shader_lookup(&programs,key);
        }
    }
    if (entry.data) {
        atomic_fetch_add_explicit(&bank_hits,1,memory_order_relaxed);
        glShaderBinary(1,&shader,0,entry.data,(int32_t)entry.size);
        return;
    }
    atomic_fetch_add_explicit(&bank_misses,1,memory_order_relaxed);
    // Older installs and incomplete banks still have individual programs.
    char path[64];
    snprintf(path,sizeof path,"app0:gxp/%c/%016llX.gxp",
             "0123456789ABCDEF"[key>>60],(unsigned long long)key);
    if (submit_gxp(shader,path)) return;

    GLint type = 0;
    glGetShaderiv(shader, GL_SHADER_TYPE, &type);
    if (cg_submit(shader,key,string,length,type)) return;
    atomic_fetch_add_explicit(&cg_fallback,1,memory_order_relaxed);
    const char *fallback = type == GL_FRAGMENT_SHADER ? "app0:gxp/dummy_fp.gxp" :
                           type == GL_VERTEX_SHADER ? "app0:gxp/dummy_vp.gxp" : NULL;
    if (!fallback || !submit_gxp(shader, fallback))
        l_error("Cannot load shader %u or its stage fallback.", shader);
}
#elif defined(USE_CG_SHADERS)
void load_shader(GLuint shader, const char *string, size_t length) {
    char *name = str_xxhsum(string, length);
    if (!name) return;
    char path[256];
    snprintf(path, sizeof path, DATA_PATH"cg/%c/%s.cg", name[0], name);
    free(name);
    uint8_t *buffer = NULL;
    size_t size = 0;
    if (file_load(path, &buffer, &size)) {
        const char *source = (const char *)buffer;
        GLint len = (GLint)size;
        glShaderSource(shader, 1, &source, &len);
        free(buffer);
    } else {
        glShaderSource(shader, 1, &string, (const GLint *)&length);
    }
}
#else
#error "Define one of (USE_GLSL_SHADERS, USE_CG_SHADERS, USE_GXP_SHADERS)"
#endif

void shader_totals(FrameContext *snapshot) {
#ifdef USE_GXP_SHADERS
    snapshot->built=atomic_load_explicit(&cg_built,memory_order_relaxed);
    snapshot->reused=atomic_load_explicit(&cg_reused,memory_order_relaxed);
    snapshot->fallback=atomic_load_explicit(&cg_fallback,memory_order_relaxed);
    snapshot->max_build_us=atomic_load_explicit(&cg_max_us,memory_order_relaxed);
    snapshot->programs=programs.count;
    snapshot->hits=atomic_load_explicit(&bank_hits,memory_order_relaxed);
    snapshot->misses=atomic_load_explicit(&bank_misses,memory_order_relaxed);
#else
    (void)snapshot;
#endif
}
