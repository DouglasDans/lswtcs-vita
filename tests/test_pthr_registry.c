#include <assert.h>
#include "../source/reimpl/pthr_registry.h"

static PthrRegistry registry = PTHR_REGISTRY_INIT;
static unsigned objects[PTHR_CAPACITY + 1];
static unsigned initialized;

static int create(void *key, const void *attr) {
    if (attr) return ENOMEM;
    ++initialized;
    *(unsigned *)key = 42;
    return 0;
}

static int destroy(void *key) {
    if (*(unsigned *)key != 42) return EBUSY;
    *(unsigned *)key = 0;
    return 0;
}

static void *worker(void *arg) {
    unsigned *key = arg;
    for (unsigned i = 0; i < 10000; ++i) {
        assert(pthr_ensure(&registry, key, create, NULL) == 0);
        assert(*key == 42);
    }
    return NULL;
}

int main(void) {
    unsigned *key = objects, *collision = key + 1;
    while (pthr_slot(key) != pthr_slot(collision)) {
        ++collision;
        assert(collision < objects + PTHR_CAPACITY);
    }
    assert(pthr_ensure(&registry, key, create, key) == ENOMEM);
    assert(!pthr_cached(&registry, key));
    pthread_t threads[4];
    for (int i = 0; i < 4; ++i)
        assert(pthread_create(&threads[i], NULL, worker, i % 2 ? key : collision) == 0);
    for (int i = 0; i < 4; ++i) assert(pthread_join(threads[i], NULL) == 0);
    assert(initialized == 2);
    assert(pthr_ensure(&registry, key, create, NULL) == 0);
    assert(pthr_cached(&registry, key));
    *key = 1;
    assert(pthr_remove(&registry, key, destroy) == EBUSY);
    assert(pthr_cached(&registry, key));
    *key = 42;
    assert(pthr_remove(&registry, key, destroy) == 0);
    assert(!pthr_cached(&registry, key));
    assert(pthr_remove(&registry, key, destroy) == EINVAL);
    for (unsigned i = 0; i < PTHR_CAPACITY; ++i)
        assert(pthr_ensure(&registry, objects + i, create, NULL) == 0);
    assert(initialized == PTHR_CAPACITY + 1);
    assert(pthr_ensure(&registry, objects + PTHR_CAPACITY, create, NULL) == EAGAIN);
    assert(pthr_ensure(&registry, key, create, NULL) == 0);
    assert(pthr_remove(&registry, key, destroy) == 0);
    assert(pthr_ensure(&registry, objects + PTHR_CAPACITY, create, NULL) == 0);
    for (unsigned i = 1; i <= PTHR_CAPACITY; ++i)
        assert(pthr_remove(&registry, objects + i, destroy) == 0);
    assert(pthread_mutex_destroy(&registry.guard) == 0);
    return 0;
}
