#pragma once
#include "render_input.h"

// The supplied vertex and fragment sources declare at most 9 and 17
// uniforms respectively. Keep the usual case allocation-free without
// reducing the maximum number of locations per linked program.
enum { LOCAL_UNIFORMS=32 };
typedef struct {
    int32_t local[LOCAL_UNIFORMS];
    int32_t *extra;
    unsigned count;
} ProgramUniforms;

static inline int32_t uniform_lookup(const ProgramUniforms *map, int location) {
    if ((unsigned)location>=map->count) return -1;
    return location<LOCAL_UNIFORMS ? map->local[location] : map->extra[location-LOCAL_UNIFORMS];
}

static inline int uniform_index(ProgramUniforms *map, int32_t token) {
    if (token==-1) return -1;
    for (unsigned i=0; i<map->count; ++i)
        if (uniform_lookup(map,i)==token) return (int)i;
    unsigned index=map->count;
    if (index>=GLUTIL_MAX_UNIFORMS) return -1;
    if (index<LOCAL_UNIFORMS) {
        map->local[index]=token;
    } else {
        if (!map->extra) {
            map->extra=malloc((GLUTIL_MAX_UNIFORMS-LOCAL_UNIFORMS)*sizeof *map->extra);
            if (!map->extra) return -1;
        }
        map->extra[index-LOCAL_UNIFORMS]=token;
    }
    ++map->count;
    return (int)index;
}

// VitaGL locations refer to storage owned by a single program lifetime.
static inline void uniform_release(ProgramUniforms *map) {
    map->count=0;
    if (map->extra) {
        free(map->extra);
        map->extra=NULL;
    }
}
