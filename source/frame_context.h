#pragma once
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <strings.h>

// Optional trailer of the Start snapshot. Record successful WorldInfo
// scene opens only, never user paths or save names.
typedef struct { uint32_t at; char area[28]; } SceneMark;
enum { FRAME_READ=1, FRAME_SEEK, FRAME_TEXTURE, FRAME_GEOMETRY, FRAME_SHADER, FRAME_SAVE,
       FRAME_COMPRESSED, FRAME_GPU_WAIT };
typedef struct { uint32_t end, duration, kind, units; } SlowOperation;
void frame_operation(uint32_t start,uint32_t end,unsigned kind,unsigned units);

enum { PHASE_OBJECTS=1, PHASE_LEVEL, PHASE_STREAM, PHASE_PREPARE, PHASE_DRAW, PHASE_SCENE };
typedef struct { uint32_t end,duration,phase; } SlowPhase;
enum { PHASE_COUNT=128, PHASE_MIN_US=16000 };

typedef struct {
    uint32_t magic, programs, hits, misses;
    SceneMark recent[4];
    uint32_t built, reused, fallback, max_build_us;
    SlowOperation operations[32];
    SlowPhase phases[PHASE_COUNT];
} FrameContext;
_Static_assert(sizeof(FrameContext)==2208,"frame context ABI");

static inline bool frame_scene(FrameContext *c,const char *path,uint32_t at) {
    if (!path) return false;
    const char *leaf=path;
    for (const char *s=path;*s;++s)
        if (*s=='/' || *s=='\\') leaf=s+1;
    size_t n=strlen(leaf);
    if (n<=4 || n-4>=sizeof c->recent[0].area || strcasecmp(leaf+n-4,".giz")) return false;
    SceneMark mark={.at=at};
    for (size_t i=0;i<n-4;++i) {
        unsigned char ch=leaf[i];
        if (!((ch>='a' && ch<='z') || (ch>='A' && ch<='Z') ||
              (ch>='0' && ch<='9') || ch=='_' || ch=='-')) return false;
        mark.area[i]=(char)ch;
    }
    memmove(c->recent+1,c->recent,3*sizeof mark);
    c->recent[0]=mark;
    return true;
}
