#pragma once
#include <psp2/shacccg.h>
#include <psp2/kernel/processmgr.h>
#include "cg_translate.h"

// The shipped programs and their verified aliases take precedence. Only the
// remaining source keys from the audited Android archive may reach the compiler.
typedef struct { uint64_t key; uint16_t length; bool pixel; } CgKey;
static const CgKey cg_keys[]={
#include "cg_keys.inc"
};
#define CG_COUNT (sizeof cg_keys/sizeof cg_keys[0])
#define CG_LIMIT (512*1024)
static ShaderEntry compiled[CG_COUNT];
static size_t cg_bytes;
static atomic_uint cg_built, cg_reused, cg_fallback, cg_max_us;
static atomic_flag cg_lock=ATOMIC_FLAG_INIT;
static SceShaccCgSourceFile cg_file;
extern GLboolean is_shark_online;

static SceShaccCgSourceFile *cg_open(const char *name,const SceShaccCgSourceLocation *from,
                                    const SceShaccCgCompileOptions *opts,const char **error) {
    (void)opts;
    (void)error;
    return !from && name && !strcmp(name,cg_file.fileName) ? &cg_file : NULL;
}

static bool cg_build(ShaderEntry *slot,const char *source,size_t len,bool pixel) {
    // Compile once per program. Do not repeatedly stall on rejected programs.
    char *scratch=malloc(len+1+20480);
    if (!scratch) return false;
    char *text=scratch+len+1;
    memcpy(scratch,source,len);
    scratch[len]=0;
    SceShaccCgCompileOptions options;
    SceShaccCgCallbackList callbacks;
    bool ok=false;
    if (cg_translate(text,20480,scratch,pixel) &&
        sceShaccCgInitializeCompileOptions(&options)>=0) {
        cg_file=(SceShaccCgSourceFile){"material.cg",text,strlen(text)};
        options.mainSourceFile=cg_file.fileName;
        options.targetProfile=pixel?SCE_SHACCCG_PROFILE_FP:SCE_SHACCCG_PROFILE_VP;
        options.entryFunctionName="main";
        options.useFx=1;
        options.optimizationLevel=3;
        options.useFastmath=1;
        options.useFastprecision=0;
        options.useFastint=1;
        sceShaccCgInitializeCallbackList(&callbacks,SCE_SHACCCG_TRIVIAL);
        callbacks.openFile=cg_open;
        const SceShaccCgCompileOutput *result=sceShaccCgCompileProgram(&options,&callbacks,0);
        if (result) {
            size_t n=result->programSize;
            const uint8_t *data=result->programData;
            if (n>=128 && n<=32768 && n<=CG_LIMIT-cg_bytes && valid_gxp(data,n) &&
                (data[20]&1)==pixel) {
                uint8_t *copy=malloc(n);
                if (copy) {
                    memcpy(copy,data,n);
                    *slot=(ShaderEntry){copy,n};
                    cg_bytes+=n;
                    ok=true;
                }
            }
            sceShaccCgDestroyCompileOutput(result);
        }
        cg_file=(SceShaccCgSourceFile){0};
    }
    free(scratch);
    if (!ok) slot->size=UINT32_MAX;
    return ok;
}

static bool cg_submit(GLuint shader,uint64_t key,const char *source,size_t len,GLint type) {
    if (!is_shark_online || (type!=GL_FRAGMENT_SHADER && type!=GL_VERTEX_SHADER)) return false;
    size_t lo=0,hi=CG_COUNT;
    while (lo<hi) {
        size_t i=lo+(hi-lo)/2;
        if (cg_keys[i].key<key) lo=i+1;
        else hi=i;
    }
    if (lo==CG_COUNT || cg_keys[lo].key!=key || cg_keys[lo].length!=len ||
        cg_keys[lo].pixel!=(type==GL_FRAGMENT_SHADER) ||
        atomic_flag_test_and_set_explicit(&cg_lock,memory_order_acquire)) return false;
    ShaderEntry *slot=&compiled[lo];
    if (slot->data) {
        atomic_fetch_add_explicit(&cg_reused,1,memory_order_relaxed);
    } else if (!slot->size && cg_bytes<CG_LIMIT) {
        uint32_t start=sceKernelGetProcessTimeLow();
        if (cg_build(slot,source,len,cg_keys[lo].pixel))
            atomic_fetch_add_explicit(&cg_built,1,memory_order_relaxed);
        uint32_t end=sceKernelGetProcessTimeLow();
        frame_operation(start,end,FRAME_SHADER,len);
        uint32_t elapsed=end-start;
        if (elapsed>atomic_load_explicit(&cg_max_us,memory_order_relaxed))
            atomic_store_explicit(&cg_max_us,elapsed,memory_order_relaxed);
    }
    ShaderEntry result=*slot;
    atomic_flag_clear_explicit(&cg_lock,memory_order_release);
    // Cached programs live for the loader's lifetime. VitaGL copies the bytes.
    if (!result.data) return false;
    glShaderBinary(1,&shader,0,result.data,(int32_t)result.size);
    return true;
}
