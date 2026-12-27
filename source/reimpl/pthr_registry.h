#ifndef VITALAB_PTHR_REGISTRY_H
#define VITALAB_PTHR_REGISTRY_H

#include <errno.h>
#include <pthread.h>
#include <stdatomic.h>
#include <stdint.h>

#define PTHR_CAPACITY 1024
#define PTHR_CACHE_SIZE 256
#define PTHR_REGISTRY_INIT { .guard = PTHREAD_MUTEX_INITIALIZER }

typedef struct {
    pthread_mutex_t guard;
    void *objects[PTHR_CAPACITY];
    _Atomic(uintptr_t) cache[PTHR_CACHE_SIZE];
} PthrRegistry;

static inline unsigned pthr_slot(const void *key) {
    uintptr_t word = (uintptr_t)key >> 2;
    return (word ^ (word >> 8)) % PTHR_CACHE_SIZE;
}

static inline int pthr_cached(PthrRegistry *r, const void *key) {
    return atomic_load_explicit(&r->cache[pthr_slot(key)], memory_order_acquire) == (uintptr_t)key;
}

// Non-null Bionic objects only. As for pthreads, destruction requires exclusive
// ownership of the object. A cache hit publishes initialization, never ownership.
// All cache writes happen under guard, including refills on hash collisions.
static inline int pthr_ensure(PthrRegistry *r, void *key,
                              int (*create)(void *, const void *), const void *attr) {
    if (pthr_cached(r, key)) return 0;
    int ret = pthread_mutex_lock(&r->guard);
    if (ret) return ret;
    unsigned slot = PTHR_CAPACITY;
    for (unsigned i = 0; i < PTHR_CAPACITY; ++i) {
        if (r->objects[i] == key) {
            slot = i;
            break;
        }
        if (!r->objects[i] && slot == PTHR_CAPACITY) slot = i;
    }
    if (slot == PTHR_CAPACITY) ret = EAGAIN;
    else if (!r->objects[slot]) {
        ret = create(key, attr);
        if (!ret) r->objects[slot] = key;
    }
    if (!ret) atomic_store_explicit(&r->cache[pthr_slot(key)], (uintptr_t)key, memory_order_release);
    pthread_mutex_unlock(&r->guard);
    return ret;
}

static inline int pthr_remove(PthrRegistry *r, void *key, int (*destroy)(void *)) {
    int ret = pthread_mutex_lock(&r->guard);
    if (ret) return ret;
    ret = EINVAL;
    for (unsigned i = 0; i < PTHR_CAPACITY; ++i) {
        if (r->objects[i] != key) continue;
        ret = destroy(key);
        if (!ret) {
            r->objects[i] = NULL;
            if (pthr_cached(r, key))
                atomic_store_explicit(&r->cache[pthr_slot(key)], 0, memory_order_release);
        }
        break;
    }
    pthread_mutex_unlock(&r->guard);
    return ret;
}
#endif
