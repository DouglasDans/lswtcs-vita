/*
 * Copyright (C) 2024 Jan Smialkowski
 *
 * This software may be modified and distributed under the terms
 * of the MIT license. See the LICENSE file for details.
 */

#include "reimpl/gl.h"
#include "reimpl/geometry_upload.h"
#include "reimpl/shoulder_art.h"
#include "reimpl/shoulder_binding.h"
#include <stdlib.h>
#include <so_util/so_util.h>
#include <stdatomic.h>

#include "utils/glutil.h"
#include "utils/program_uniforms.h"
#include "utils/logger.h"

#include <psp2/kernel/clib.h>
#include <psp2/kernel/processmgr.h>
#include "frame_context.h"

#define PROGRAM_UNIFORM_SPEEDHACK
//#define SKIP_ERROR_HANDLING

extern _Thread_local _egl_context *current_context;
static ProgramUniforms program_maps[GLUTIL_MAX_PROGRAMS];

GLint find_uniform(GLuint p, GLint u);

void glActiveTexture_soloader(GLenum texture) {
#ifndef SKIP_ERROR_HANDLING
    if (current_context == NULL) {
#ifdef DEBUG_OPENGL
        sceClibPrintf("[gl_dbg][no_context] glActiveTexture<%p>(texture: %u)\n", __builtin_return_address(0), texture);
#endif
        return;
    }
#endif

    if (texture < GL_TEXTURE0 || texture - GL_TEXTURE0 >= 16) return;
    current_context->texture = texture - GL_TEXTURE0;
    if (current_context->is_pbuffer == EGL_FALSE) {
        glActiveTexture(texture);
    }
}

void glBindBuffer_soloader(GLenum target, GLuint buffer) {
#ifndef SKIP_ERROR_HANDLING
    if (current_context == NULL) {
#ifdef DEBUG_OPENGL
        sceClibPrintf("[gl_dbg][no_context] glBindBuffer<%p>(target: %u, buffer: %u)\n", __builtin_return_address(0),
                      target, buffer);
#endif
        return;
    }
#endif

    if (target != GL_ARRAY_BUFFER && target != GL_ELEMENT_ARRAY_BUFFER) return;
    current_context->buffers[target - GL_ARRAY_BUFFER] = buffer;
    if (current_context->is_pbuffer == EGL_FALSE) {
        glBindBuffer(target, buffer);
    }
}

void glBindTexture_soloader(GLenum target, GLuint texture) {
#ifndef SKIP_ERROR_HANDLING
    if (current_context == NULL) {
#ifdef DEBUG_OPENGL
        sceClibPrintf("[gl_dbg][no_context] glBindTexture<%p>(target: %u, texture: %u)\n", __builtin_return_address(0),
                      target, texture);
#endif
        return;
    }
#endif

    const size_t i = target == GL_TEXTURE_2D ? 0 : 1;
    current_context->textures[current_context->texture * 2 + i] = texture;
    if (current_context->is_pbuffer == EGL_FALSE) {
        glBindTexture(target, texture);
    }
}

extern so_module so_mod;

// The Android image remains resident for the lifetime of this loader.
// Validate it once, only when this particular upload path is reached.
static bool geometry_pair_supported(void) {
    static atomic_int supported;
    int result = atomic_load_explicit(&supported, memory_order_relaxed);
    if (!result) {
        uintptr_t code = so_symbol(&so_mod, "_Z19NuIOSDLGeomCallbackPv");
        bool match = so_mod.text_size >= GEOMETRY_OFFSET + GEOMETRY_BYTES &&
                     code == so_mod.text_base + GEOMETRY_OFFSET &&
                     geometry_callback_valid((const uint8_t *)code, so_mod.text_size - GEOMETRY_OFFSET);
        result = match ? 1 : -1;
        atomic_store_explicit(&supported, result, memory_order_relaxed);
    }
    return result > 0;
}

__attribute__((noinline))
void glBufferData_soloader(GLenum target, GLsizei size, const void *data, GLenum usage) {
#ifndef SKIP_ERROR_HANDLING
    if (current_context == NULL) {
#ifdef DEBUG_OPENGL
        sceClibPrintf("[gl_dbg][no_context] glBufferData<%p>(target: %u, size: %i, data: %p, usage: %u)\n",
                      __builtin_return_address(0), target, size, data, usage);
#endif
        return;
    }
#endif

    if (target != GL_ARRAY_BUFFER && target != GL_ELEMENT_ARRAY_BUFFER) return;
    GLuint buffer = current_context->buffers[target - GL_ARRAY_BUFFER];
    // VitaGL replaces the storage on every upload. The second call also
    // retires the old GPU buffer, so no empty intermediate allocation is needed.
    if (buffer && geometry_orphan((uintptr_t)__builtin_return_address(0) - so_mod.text_base,
                                  target, size, data, usage) && geometry_pair_supported()) return;
    uint32_t start=size>=65536?sceKernelGetProcessTimeLow():0;
    glNamedBufferData(buffer, size, data, usage);
    if (size>=65536) frame_operation(start,sceKernelGetProcessTimeLow(),FRAME_GEOMETRY,size);
}

void glBufferSubData_soloader(GLenum target, GLintptr offset, GLsizeiptr size, const void *data) {
#ifndef SKIP_ERROR_HANDLING
    if (current_context == NULL) {
#ifdef DEBUG_OPENGL
        sceClibPrintf("[gl_dbg][no_context] glBufferSubData<%p>(target: %u, offset: %i, size: %i, data: %p)\n",
                      __builtin_return_address(0), target, offset, size, data);
#endif
        return;
    }
#endif

    if (target != GL_ARRAY_BUFFER && target != GL_ELEMENT_ARRAY_BUFFER) return;
    glNamedBufferSubData(current_context->buffers[target - GL_ARRAY_BUFFER], offset, size, data);
}

void glCompressedTexImage2D_soloader(GLenum target, GLint level, GLenum internalformat, GLsizei width, GLsizei height,
                                     GLint border, GLsizei imageSize, const void *data) {
#ifndef SKIP_ERROR_HANDLING
    if (current_context == NULL) {
#ifdef DEBUG_OPENGL
        sceClibPrintf(
            "[gl_dbg][no_context] glCompressedTexImage2D<%p>(target: %u, level: %i, internalformat: %u, width: %i, height: %i, border: %i, imageSize: %i, data: %p)\n",
            __builtin_return_address(0), target, level, internalformat, width, height, border, imageSize, data);
#endif
        return;
    }
#endif

    const size_t i = target == GL_TEXTURE_2D ? 0 : 1;
    const bool measure=imageSize>=4096;
    uint32_t start=measure?sceKernelGetProcessTimeLow():0;
    glCompressedTextureImage2D(current_context->textures[current_context->texture * 2 + i], target, level,
                               internalformat, width, height, border, imageSize, data);
    if (measure) frame_operation(start,sceKernelGetProcessTimeLow(),FRAME_COMPRESSED,imageSize);
}

void glCopyTexImage2D_soloader(GLenum target, GLint level, GLenum internalformat, GLint x, GLint y, GLsizei width,
                               GLsizei height, GLint border) {
#ifndef SKIP_ERROR_HANDLING
    if (current_context == NULL) {
#ifdef DEBUG_OPENGL
        sceClibPrintf(
            "[gl_dbg][no_context] glCopyTexImage2D<%p>(target: %u, level: %i, internalformat: %u, x: %i, y: %i, width: %i, height: %i, border: %i)\n",
            __builtin_return_address(0), target, level, internalformat, x, y, width, height, border);
#endif
        return;
    }
#endif

    if (current_context->is_pbuffer == EGL_FALSE) {
        glCopyTexImage2D(target, level, internalformat, x, y, width, height, border);
    } else {
        l_error("glCopyTexImage2D called from a pbuffer context");
        //glCopyTexImage2D(target, level, internalformat, x, y, width, height, border);
    }
}

void glGenerateMipmap_soloader(GLenum target) {
#ifndef SKIP_ERROR_HANDLING
    if (current_context == NULL) {
#ifdef DEBUG_OPENGL
        sceClibPrintf("[gl_dbg][no_context] glGenerateMipmap<%p>(target: %u)\n", __builtin_return_address(0), target);
#endif
        return;
    }
#endif

    const size_t i = target == GL_TEXTURE_2D ? 0 : 1;
    glGenerateTextureMipmap(current_context->textures[current_context->texture * 2 + i]);
}

void glGetIntegerv_soloader(GLenum pname, GLint *data) {
#ifndef SKIP_ERROR_HANDLING
    if (current_context == NULL) {
#ifdef DEBUG_OPENGL
        sceClibPrintf("[gl_dbg][no_context] glGetIntegerv<%p>(pname: %u, data: %p)\n", __builtin_return_address(0),
                      pname, data);
#endif
        return;
    }
#endif

    switch (pname) {
        case GL_ACTIVE_TEXTURE:
            *data = current_context->texture + GL_TEXTURE0;
            return;
        case GL_ARRAY_BUFFER_BINDING:
            *data = current_context->buffers[0];
            return;
        case GL_CURRENT_PROGRAM:
            *data = current_context->program + 1;
            return;
        case GL_ELEMENT_ARRAY_BUFFER_BINDING:
            *data = current_context->buffers[1];
            return;
        case GL_TEXTURE_BINDING_2D:
            *data = current_context->textures[current_context->texture * 2 + 0];
            return;
        case GL_TEXTURE_BINDING_CUBE_MAP:
            *data = current_context->textures[current_context->texture * 2 + 1];
            return;
        default:
            glGetIntegerv(pname, data);
            return;
    }
}

const GLubyte *glGetString_soloader(GLenum name) {
#ifndef SKIP_ERROR_HANDLING
    if (current_context == NULL) {
#ifdef DEBUG_OPENGL
        sceClibPrintf("[gl_dbg][no_context] glGetString<%p>(name: %u)\n", __builtin_return_address(0), name);
#endif
        return NULL;
    }
#endif

    switch (name) {
        case GL_VENDOR:
            return "Imagination Technologies";
        case GL_RENDERER:
            return "PowerVR SGX 544MP";
        default:
            return glGetString(name);
    }
}

GLint glGetUniformLocation_soloader(GLuint program, const GLchar *name) {
    if (!program || program > GLUTIL_MAX_PROGRAMS || !name) return -1;
#ifndef SKIP_ERROR_HANDLING
    if (current_context == NULL) {
#ifdef DEBUG_OPENGL
        sceClibPrintf("[gl_dbg][no_context] glGetUniformLocation<%p>(program: %u, name: %s)\n",
                      __builtin_return_address(0), program, name);
#endif
        return -1;
    }
#endif

#ifdef DEBUG_OPENGL
    const GLint original = glGetUniformLocation(program, name);
    const GLint mapped = find_uniform(program, original);
    sceClibPrintf("[gl_dbg] glGetUniformLocation<%p>(program: %u, name: %s): %p => %d", __builtin_return_address(0),
                  program, name, (void *) original, mapped);
    return mapped;
#else
    return find_uniform(program, glGetUniformLocation(program, name));
#endif
}

// VitaGL calls sceGxmFinish when deleting a linked program. Preserve the
// wait and mark it separately from time spent presenting a frame.
void timed_finish(void) {
    uint32_t start=sceKernelGetProcessTimeLow();
    glFinish();
    frame_operation(start,sceKernelGetProcessTimeLow(),FRAME_GPU_WAIT,0);
}

void timed_delete_program(GLuint program) {
    if (!program || program>GLUTIL_MAX_PROGRAMS) return;
    uniform_release(&program_maps[program-1]);
    if (current_context && current_context->program==program-1)
        glUseProgram_soloader(0);
    uint32_t start=sceKernelGetProcessTimeLow();
    glDeleteProgram(program);
    frame_operation(start,sceKernelGetProcessTimeLow(),FRAME_GPU_WAIT,program);
}

void glLinkProgram_soloader(GLuint program) {
    // This is kinda crude, but it fixes for double linking of some shaders
    if (__builtin_return_address(0) == (void *)0x98576668) {
        return;
    }
    glLinkProgram(program);
}

extern void shoulder_font_loaded(bool ready);

// Only touch a freshly uploaded, verified font. VitaGL generates each
// subsequent RGBA mip from the base image. Never sub-update a mip level.
static bool upload_shoulders(GLuint texture,const unsigned char *pixels) {
    if (!shoulder_storage(texture,current_context->is_pbuffer!=EGL_FALSE)) return false;
    unsigned char *key=malloc(SHOULDER_BYTES);
    if (!key) return false;
    for (int left=0;left<=1;++left) {
        draw_shoulder(key,pixels,left);
        glTextureSubImage2D(texture,GL_TEXTURE_2D,0,454,48*left,SHOULDER_WIDTH,
                            SHOULDER_HEIGHT,GL_RGBA,GL_UNSIGNED_BYTE,key);
    }
    free(key);
    return true;
}

void glTexImage2D_soloader(GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height,
                           GLint border, GLenum format, GLenum type, const void *pixels) {
#ifndef SKIP_ERROR_HANDLING
    if (current_context == NULL) {
#ifdef DEBUG_OPENGL
        sceClibPrintf(
            "[gl_dbg][no_context] glTexImage2D<%p>(target: %u, level: %i, internalformat: %i, width: %i, height: %i, border: %i, format: %u, type: %u, pixels: %p)\n",
            __builtin_return_address(0), target, level, internalformat, width, height, border, format, type, pixels);
#endif
        return;
    }
#endif

    const size_t i = target == GL_TEXTURE_2D ? 0 : 1;
    GLuint texture=current_context->textures[current_context->texture * 2 + i];
    bool measure=!level && width>=64 && height>=64;
    uint32_t start=measure?sceKernelGetProcessTimeLow():0;
    glTextureImage2D(texture,target,level,internalformat,width,height,border,format,type,pixels);
    if (measure) frame_operation(start,sceKernelGetProcessTimeLow(),FRAME_TEXTURE,(unsigned)width*height);
    if (target==GL_TEXTURE_2D && !level && !border && width==1024 && height==1024 &&
        internalformat==GL_RGBA && format==GL_RGBA && type==GL_UNSIGNED_BYTE &&
        shoulder_source(pixels))
        shoulder_font_loaded(upload_shoulders(texture,pixels));
}

void glTexParameteri_soloader(GLenum target, GLenum pname, GLint param) {
#ifndef SKIP_ERROR_HANDLING
    if (current_context == NULL) {
#ifdef DEBUG_OPENGL
        sceClibPrintf("[gl_dbg][no_context] glTexParameteri<%p>(target: %u, pname: %u, param: %i)\n",
                      __builtin_return_address(0), target, pname, param);
#endif
        return;
    }
#endif

    const size_t i = target == GL_TEXTURE_2D ? 0 : 1;
    glTextureParameteri(current_context->textures[current_context->texture * 2 + i], target, pname, param);
}

static inline GLint current_uniform(GLint location) {
    if (!current_context || !valid_uniform(current_context->program,location)) {
#ifdef DEBUG_OPENGL
        sceClibPrintf("[gl_dbg] No valid program for uniform %i\n", location);
#endif
        return -1;
    }
    return uniform_lookup(&program_maps[current_context->program],location);
}

void glUniform1fv_soloader(GLint location, GLsizei count, const GLfloat *value) {
    GLint native=current_uniform(location);
    if (native==-1) return;
#ifdef PROGRAM_UNIFORM_SPEEDHACK
    glUniform1fv(native, count, value);
#else
    glProgramUniform1fv(current_context->program + 1,
                        native, count, value);
#endif
}

void glUniform1i_soloader(GLint location, GLint v0) {
    GLint native=current_uniform(location);
    if (native==-1) return;
#ifdef PROGRAM_UNIFORM_SPEEDHACK
    glUniform1i(native, v0);
#else
    glProgramUniform1i(current_context->program + 1,
                       native, v0);
#endif
}

void glUniform2fv_soloader(GLint location, GLsizei count, const GLfloat *value) {
    GLint native=current_uniform(location);
    if (native==-1) return;
#ifdef PROGRAM_UNIFORM_SPEEDHACK
    glUniform2fv(native, count, value);
#else
    glProgramUniform2fv(current_context->program + 1,
                        native, count, value);
#endif
}

void glUniform3fv_soloader(GLint location, GLsizei count, const GLfloat *value) {
    GLint native=current_uniform(location);
    if (native==-1) return;
#ifdef PROGRAM_UNIFORM_SPEEDHACK
    glUniform3fv(native, count, value);
#else
    glProgramUniform3fv(current_context->program + 1,
                        native, count, value);
#endif
}

void glUniform4fv_soloader(GLint location, GLsizei count, const GLfloat *value) {
    GLint native=current_uniform(location);
    if (native==-1) return;
#ifdef PROGRAM_UNIFORM_SPEEDHACK
    glUniform4fv(native, count, value);
#else
    glProgramUniform4fv(current_context->program + 1,
                        native, count, value);
#endif
}

void glUseProgram_soloader(GLuint program) {
    if (!current_context || program > GLUTIL_MAX_PROGRAMS) return;
    current_context->program = program == 0 ? UINT32_MAX : program - 1;
    if (current_context->is_pbuffer == EGL_FALSE) {
        glUseProgram(program);
    }
}

GLint find_uniform(const GLuint p, const GLint u) {
    if (!p || p>GLUTIL_MAX_PROGRAMS) return -1;
    return uniform_index(&program_maps[p-1],u);
}
