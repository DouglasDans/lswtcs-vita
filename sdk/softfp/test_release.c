#include <assert.h>
#include <pthread.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

#define MAX_TRACK 32
typedef struct CAudioPlayer CAudioPlayer;
typedef struct { bool mClearRequested; struct { unsigned count; } mState; } Queue;
typedef struct {
    Queue *mBufferQueue;
    CAudioPlayer *mAudioPlayer;
    const void *mReader;
    unsigned mAvail;
} Track;
typedef struct {
    bool mDestroyRequested;
    unsigned mActiveMask;
    Track mTracks[MAX_TRACK];
} IOutputMixExt;
typedef struct {
    struct { pthread_mutex_t mMutex; } mObject;
    IOutputMixExt mOutputMixExt;
} COutputMix;
struct CAudioPlayer {
    Track *mTrack;
    Queue mBufferQueue;
    bool mDestroyRequested;
};
#include "release.h"

static COutputMix mix = {.mObject = {PTHREAD_MUTEX_INITIALIZER}};
static pthread_mutex_t guard = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t signal_ready = PTHREAD_COND_INITIALIZER;
static bool held, done;

static void *mixing(void *unused) {
    (void)unused;
    assert(!pthread_mutex_lock(&mix.mObject.mMutex));
    pthread_mutex_lock(&guard);
    held = true;
    pthread_cond_signal(&signal_ready);
    while (!done) pthread_cond_wait(&signal_ready, &guard);
    pthread_mutex_unlock(&guard);
    assert(!pthread_mutex_unlock(&mix.mObject.mMutex));
    return NULL;
}

int main(void) {
    IOutputMixExt *m = &mix.mOutputMixExt;
    Track *t = &m->mTracks[31];
    CAudioPlayer p = {.mTrack = t};
    t->mAudioPlayer = &p;
    t->mBufferQueue = &p.mBufferQueue;
    m->mActiveMask = (1u << 31) | 1u;

    pthread_t th;
    assert(!pthread_create(&th, NULL, mixing, NULL));
    pthread_mutex_lock(&guard);
    while (!held) pthread_cond_wait(&signal_ready, &guard);
    assert(!try_release_drained(&p, &mix));
    assert(t->mAudioPlayer == &p && p.mTrack == t);
    done = true;
    pthread_cond_signal(&signal_ready);
    pthread_mutex_unlock(&guard);
    assert(!pthread_join(th, NULL));

    p.mBufferQueue.mState.count = 1;
    assert(!try_release_drained(&p, &mix));
    p.mBufferQueue.mState.count = 0;
    p.mBufferQueue.mClearRequested = true;
    assert(!try_release_drained(&p, &mix));
    p.mBufferQueue.mClearRequested = false;
    m->mDestroyRequested = true;
    assert(!try_release_drained(&p, &mix));
    m->mDestroyRequested = false;
    t->mAvail = 4;
    assert(!try_release_drained(&p, &mix));
    t->mAvail = 0;
    t->mAudioPlayer = NULL;
    assert(!try_release_drained(&p, &mix));
    t->mAudioPlayer = &p;
    assert(try_release_drained(&p, &mix));
    assert(m->mActiveMask == 1u && !p.mTrack && !t->mAudioPlayer && !t->mBufferQueue);
    assert(!try_release_drained(&p, &mix));
    assert(!pthread_mutex_trylock(&mix.mObject.mMutex));
    assert(!pthread_mutex_unlock(&mix.mObject.mMutex));
    assert(!pthread_mutex_destroy(&mix.mObject.mMutex));
}
