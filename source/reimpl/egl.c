/*
 * Copyright (C) 2022-2024 Volodymyr Atamanenko
 * Copyright (C) 2024      Jan Smialkowski
 *
 * This software may be modified and distributed under the terms
 * of the MIT license. See the LICENSE file for details.
 */

#include "reimpl/egl.h"

#include "utils/glutil.h"
#include "utils/logger.h"

#include <string.h>
#include <stdlib.h>

extern _Thread_local _egl_context* current_context;

static void display_tick(void *framebuf);

EGLBoolean eglInitialize(EGLDisplay dpy, EGLint *major, EGLint *minor) {
    l_debug("eglInitialize(0x%x)", (int)dpy);

    vglInitWithCustomThreshold(0, 960, 544, 18 * 1024 * 1024, 0, 0, 0, SCE_GXM_MULTISAMPLE_2X);

    vglSetDisplayCallback(display_tick);

    if (major) *major = 2;
    if (minor) *minor = 2;

    return EGL_TRUE;
}

EGLBoolean eglQueryContext(EGLDisplay dpy, EGLContext ctx, EGLint attribute,
                           EGLint *value) {
    EGLBoolean ret = EGL_TRUE;
    switch (attribute) {
        case EGL_CONFIG_ID:
            *value = 0;
            break;
        case EGL_CONTEXT_CLIENT_TYPE:
            *value = EGL_OPENGL_ES_API;
            break;
        case EGL_CONTEXT_CLIENT_VERSION:
            *value = 2;
            break;
        case EGL_RENDER_BUFFER:
            *value = EGL_BACK_BUFFER;
            break;
        default:
            l_error("eglQueryContext / EGL_BAD_ATTRIBUTE: 0x%x", attribute);
            ret = EGL_FALSE;
            break;
    }

    return ret;
}


EGLBoolean eglQuerySurface(EGLDisplay dpy, EGLSurface eglSurface,
                           EGLint attribute, EGLint *value) {
    EGLBoolean ret = EGL_TRUE;
    switch (attribute) {
        case EGL_CONFIG_ID:
            *value = 0;
            break;
        case EGL_WIDTH:
            *value = 960;
            break;
        case EGL_HEIGHT:
            *value = 544;
            break;
        case EGL_TEXTURE_FORMAT:
            *value = EGL_TEXTURE_RGBA;
            break;
        case EGL_TEXTURE_TARGET:
            *value = EGL_TEXTURE_2D;
            break;
        case EGL_SWAP_BEHAVIOR:
            *value = EGL_BUFFER_PRESERVED;
            break;
        case EGL_LARGEST_PBUFFER:
        case EGL_MIPMAP_TEXTURE:
            *value = EGL_FALSE;
            break;
        case EGL_MIPMAP_LEVEL:
            *value = 0;
            break;
        case EGL_MULTISAMPLE_RESOLVE:
            // ignored when creating the surface, return default
            *value = EGL_MULTISAMPLE_RESOLVE_DEFAULT;
            break;
        case EGL_HORIZONTAL_RESOLUTION:
        case EGL_VERTICAL_RESOLUTION:
            *value = 220 * EGL_DISPLAY_SCALING; // VITA DPI is 220
            break;
        case EGL_PIXEL_ASPECT_RATIO:
            // Please don't ask why * EGL_DISPLAY_SCALING, the document says it
            *value = 960 / 544 * EGL_DISPLAY_SCALING;
            break;
        case EGL_RENDER_BUFFER:
            *value = EGL_BACK_BUFFER;
            break;
        case EGL_VG_COLORSPACE:
            // ignored when creating the surface, return default
            *value = EGL_VG_COLORSPACE_sRGB;
            break;
        case EGL_VG_ALPHA_FORMAT:
            // ignored when creating the surface, return default
            *value = EGL_VG_ALPHA_FORMAT_NONPRE;
            break;
        case EGL_TIMESTAMPS_ANDROID:
            *value = EGL_FALSE;
            break;
        default:
            l_error("eglQuerySurface / EGL_BAD_ATTRIBUTE: 0x%x", attribute);
            ret = EGL_FALSE;
            break;
    }

    return ret;
}


EGLBoolean eglGetConfigAttrib(EGLDisplay display, EGLConfig config,
                              EGLint attribute, EGLint * value) {
    switch (attribute) {
        case EGL_ALPHA_SIZE: {
            *value = 8;
            break;
        }
        case EGL_ALPHA_MASK_SIZE: {
            *value = 8;
            break;
        }
        case EGL_BIND_TO_TEXTURE_RGB: {
            *value = EGL_TRUE;
            break;
        }
        case EGL_BIND_TO_TEXTURE_RGBA: {
            *value = EGL_TRUE;
            break;
        }
        case EGL_BLUE_SIZE: {
            *value = 8;
            break;
        }
        case EGL_BUFFER_SIZE: {
            *value = 32;
            break;
        }
        case EGL_COLOR_BUFFER_TYPE: {
            *value = EGL_RGB_BUFFER;
            break;
        }
        case EGL_CONFIG_CAVEAT: {
            *value = EGL_NONE;
            break;
        }
        case EGL_CONFIG_ID: {
            *value = 0;
            break;
        }
        case EGL_CONFORMANT: {
            *value = 0;
            break;
        }
        case EGL_DEPTH_SIZE: {
            *value = 24;
            break;
        }
        case EGL_GREEN_SIZE: {
            *value = 8;
            break;
        }
        case EGL_LEVEL: {
            *value = 0;
            break;
        }
        case EGL_LUMINANCE_SIZE: {
            *value = 0;
            break;
        }
        case EGL_MAX_PBUFFER_WIDTH: {
            *value = 0;
            break;
        }
        case EGL_MAX_PBUFFER_HEIGHT: {
            *value = 0;
            break;
        }
        case EGL_MAX_PBUFFER_PIXELS: {
            *value = 0;
            break;
        }
        case EGL_MAX_SWAP_INTERVAL: {
            *value = 0;
            break;
        }
        case EGL_MIN_SWAP_INTERVAL: {
            *value = 0;
            break;
        }
        case EGL_NATIVE_RENDERABLE: {
            *value = 0;
            break;
        }
        case EGL_NATIVE_VISUAL_ID: {
            *value = 0;
            break;
        }
        case EGL_NATIVE_VISUAL_TYPE: {
            *value = 0;
            break;
        }
        case EGL_RED_SIZE: {
            *value = 8;
            break;
        }
        case EGL_RENDERABLE_TYPE: {
            *value = EGL_OPENGL_ES_BIT | EGL_OPENGL_ES2_BIT | EGL_OPENGL_BIT;
            break;
        }
        case EGL_SAMPLE_BUFFERS: {
            *value = 0;
            break;
        }
        case EGL_SAMPLES: {
            *value = 0;
            break;
        }
        case EGL_STENCIL_SIZE: {
            *value = 8;
            break;
        }
        case EGL_SURFACE_TYPE: {
            *value = 0 | EGL_WINDOW_BIT;
            break;
        }
        case EGL_TRANSPARENT_TYPE: {
            *value = 0;
            break;
        }
        case EGL_TRANSPARENT_RED_VALUE: {
            *value = 0;
            break;
        }
        case EGL_TRANSPARENT_GREEN_VALUE: {
            *value = 0;
            break;
        }
        case EGL_TRANSPARENT_BLUE_VALUE: {
            *value = 0;
            break;
        }
        default:
            l_error("eglGetConfigAttrib / EGL_BAD_ATTRIBUTE: 0x%x", attribute);
            return EGL_FALSE;
    }
    return EGL_TRUE;
}

EGLBoolean eglChooseConfig(EGLDisplay dpy, const EGLint *attrib_list,
                           EGLConfig *configs, EGLint config_size,
                           EGLint *num_config) {
    if (!num_config) {
        return EGL_BAD_PARAMETER;
    }

    if (!configs) {
        *num_config = 1;
        return EGL_TRUE;
    }

    *configs = strdup("conf");
    *num_config = 1;

    return EGL_TRUE;
}

EGLContext eglCreateContext(EGLDisplay dpy, EGLConfig config,
                            EGLContext share_context,
                            const EGLint *attrib_list) {
    _egl_context *context = calloc(1, sizeof(_egl_context));
    if (context) context->program = UINT32_MAX;
    return context;
}

EGLSurface eglCreatePbufferSurface(EGLDisplay dpy, EGLConfig config,
                                   const EGLint *attrib_list) {
    // Just something that is a valid pointer which can be freed later
    return strdup("pbuffer");
}

EGLSurface eglCreateWindowSurface(EGLDisplay dpy, EGLConfig config,
                                  void * win, const EGLint *attrib_list) {
    // Just something that is a valid pointer which can be freed later
    return strdup("window");
}

EGLBoolean eglMakeCurrent(EGLDisplay dpy, EGLSurface draw, EGLSurface read,
                          EGLContext ctx) {
    _egl_context *context = ctx;

    if (context == NULL) {
        current_context = NULL;
        return EGL_TRUE;
    }

    if (draw == NULL || read == NULL) {
        return EGL_FALSE;
    }

    context->is_pbuffer = ((char *) draw)[0] == 'p' ? EGL_TRUE : EGL_FALSE;
    current_context = context;

    return EGL_TRUE;
}

EGLBoolean eglDestroyContext (EGLDisplay dpy, EGLContext ctx) {
    if (ctx) free(ctx);
    return EGL_TRUE;
}

EGLBoolean eglDestroySurface (EGLDisplay dpy, EGLSurface surface) {
    if (surface) free(surface);
    return EGL_TRUE;
}

EGLBoolean eglTerminate(EGLDisplay dpy) {
    // TODO: Maybe keep track of contexts and free
    return EGL_TRUE;
}

EGLContext eglGetCurrentContext (void) {
    return current_context;
}

char const * eglQueryString(EGLDisplay display, EGLint name) {
    switch (name) {
    case EGL_CLIENT_APIS:
        return "OpenGL OpenGL_ES";
    case EGL_VENDOR:
        return "Rinnegatamante";
    case EGL_VERSION:
        return "2.2 VitaGL";
    case EGL_EXTENSIONS:
        return "EGL_KHR_image "
               "EGL_KHR_image_base "
               "EGL_KHR_image_pixmap "
               "EGL_KHR_gl_texture_2D_image "
               "EGL_KHR_gl_texture_cubemap_image "
               "EGL_KHR_gl_renderbuffer_image "
               "EGL_KHR_fence_sync "
               "EGL_NV_system_time "
               "EGL_ANDROID_image_native_buffer ";
    default:
        return NULL;
    }
}

EGLBoolean eglGetConfigs(EGLDisplay display, EGLConfig * configs,
                         EGLint config_size, EGLint * num_config) {
    if (!num_config) {
        l_error("eglGetConfigs / EGL_BAD_PARAMETER");
        return EGL_FALSE;
    }

    if (configs && config_size > 0) {
        *configs = strdup("conf");
    }

    *num_config = 1;

    return EGL_TRUE;
}

#include "frame_queue.h"
#include <psp2/kernel/threadmgr.h>
#include "frame_context.h"
#include <pthread.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/io/fcntl.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdatomic.h>

static FrameTrace submitted, displayed;
static pthread_mutex_t scene_lock=PTHREAD_MUTEX_INITIALIZER;
static FrameContext context={.magic=0x34585443}; // CTX4
extern void shader_totals(FrameContext *snapshot);

void frame_scene_loaded(const char *name) {
    pthread_mutex_lock(&scene_lock);
    frame_scene(&context,name,sceKernelGetProcessTimeLow());
    pthread_mutex_unlock(&scene_lock);
}

// Called immediately before sceDisplaySetFrameBuf, not after scanout.
// No allocation, locks, file operations or window copies in either producer.
static void display_tick(void *framebuf) {
    (void)framebuf;
    frame_record(&displayed, sceKernelGetProcessTimeLow(), 0);
}

EGLBoolean timed_swap(EGLDisplay display, EGLSurface surface) {
    uint32_t before = sceKernelGetProcessTimeLow();
    EGLBoolean result = eglSwapBuffers(display, surface);
    if (result && frame_is_window(surface)) {
        uint32_t after = sceKernelGetProcessTimeLow();
        frame_record(&submitted, after, after - before);
    }
    return result;
}

static bool save_window(const char *path, const FrameWindow *window,const FrameContext *info) {
    const char *tmp = DATA_PATH "frame-capture.tmp";
    FILE *f = fopen(tmp, "wb");
    if (!f) return false;
    bool written = fwrite(window, sizeof(*window), 1, f) == 1;
    if (written && info) written=fwrite(info,sizeof *info,1,f)==1;
    if (fclose(f) != 0 || !written) return false;
    // Vita newlib rename removes its destination before attempting the move.
    // Use native moves and preserve the old capture if replacement fails.
    if (sceIoRename(tmp, path) >= 0) return true;
    char backup[sizeof(DATA_PATH "display30-0.bin.bak")];
    snprintf(backup, sizeof backup, "%s.bak", path);
    if (sceIoRename(path, backup) < 0) return false;
    if (sceIoRename(tmp, path) < 0) {
        sceIoRename(backup, path);
        return false;
    }
    sceIoRemove(backup);
    return true;
}

static FrameQueue captures;
static atomic_int capture_signal=-1;

void frame_operation(uint32_t start,uint32_t end,unsigned kind,unsigned units) {
    static unsigned next;
    uint32_t elapsed=end-start;
    if (elapsed<8000 || pthread_mutex_trylock(&scene_lock)) return;
    context.operations[next++%32]=(SlowOperation){end,elapsed,kind,units};
    pthread_mutex_unlock(&scene_lock);
}

// Keep slow game passes separate from the I/O history. No waiting or
// allocation on the main thread, even while Start is copying a snapshot.
uint32_t phase_begin(void) {
    return sceKernelGetProcessTimeLow();
}

void phase_end(uint32_t start,unsigned phase) {
    static unsigned next;
    uint32_t end=sceKernelGetProcessTimeLow();
    if (end-start<PHASE_MIN_US || pthread_mutex_trylock(&scene_lock)) return;
    context.phases[next++%PHASE_COUNT]=(SlowPhase){end,end-start,phase};
    pthread_mutex_unlock(&scene_lock);
}

void frame_capture_enable(void) {
    atomic_store(&capture_signal,sceKernelCreateSema("FrameWriter",0,0,CAPTURE_SLOTS,NULL));
}

// Snapshot both histories at the Start edge. No filesystem access or waits
// on the controls thread, including when the writer falls behind.
void frame_capture_tick(bool start) {
    if (!start) return;
    int signal=atomic_load(&capture_signal);
    if (signal<0) return;
    FrameCapture *c=frame_reserve(&captures);
    if (!c || !frame_read(&submitted,&c->render)) return;
    c->display_head=frame_read(&displayed,&c->display);
    if (pthread_mutex_trylock(&scene_lock)) return;
    c->info=context;
    pthread_mutex_unlock(&scene_lock);
    shader_totals(&c->info);
    frame_publish(&captures);
    if (sceKernelSignalSema(signal,1)<0) atomic_store(&capture_signal,-1);
}

static void save_capture(const FrameCapture *c) {
    static unsigned slot, last_display_head;
    char frames[] = DATA_PATH "frames25-0.bin";
    char cadence[] = DATA_PATH "display30-0.bin";
    frames[sizeof(frames) - 6] = cadence[sizeof(cadence) - 6] = (char)('0' + slot);
    if (!save_window(frames,&c->render,&c->info)) return;
    if (c->display_head && c->display_head!=last_display_head &&
        save_window(cadence,&c->display,NULL)) last_display_head=c->display_head;
    slot = (slot + 1) % 4;
}

// Reuse the startup thread after the game and controls threads are running.
void frame_capture_writer(void) {
    int signal=atomic_load(&capture_signal);
    if (signal<0) return;
    while (sceKernelWaitSema(signal,1,NULL)>=0) {
        const FrameCapture *c=frame_pending(&captures);
        if (!c) continue;
        uint32_t start=sceKernelGetProcessTimeLow();
        save_capture(c);
        frame_operation(start,sceKernelGetProcessTimeLow(),FRAME_SAVE,0);
        frame_release(&captures);
    }
    atomic_store(&capture_signal,-1);
}
