#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <pthread.h>
#include <string.h>
#include "vita_mix.h"

typedef struct { struct { int mItf; } mOutputMixExt; } COutputMix;
typedef struct {
    pthread_mutex_t lock;
    pthread_cond_t changed;
    COutputMix *mOutputMix;
    bool mOutputRunning, mOutputStop;
} IEngine;
typedef int SceAudioOutChannelFlag;
enum { SndFile_NUMBUFS=2, SCE_AUDIO_OUT_PORT_TYPE_BGM=1, SCE_AUDIO_OUT_MODE_STEREO=1,
       SCE_AUDIO_VOLUME_FLAG_L_CH=1, SCE_AUDIO_VOLUME_FLAG_R_CH=2 };
#define interface_lock_shared(e) pthread_mutex_lock(&(e)->lock)
#define interface_unlock_shared(e) pthread_mutex_unlock(&(e)->lock)
#define interface_lock_exclusive(e) interface_lock_shared(e)
#define interface_unlock_exclusive(e) interface_unlock_shared(e)
#define interface_cond_wait(e) pthread_cond_wait(&(e)->changed,&(e)->lock)
#define interface_cond_broadcast(e) pthread_cond_broadcast(&(e)->changed)
#define sceClibMemset memset

// Simulated device I/O completes independently of the engine condition.
static pthread_mutex_t device=PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t device_ready=PTHREAD_COND_INITIALIZER;
static bool finish_output;
static int attempts,delays,mixed,maintenance,released,outputs,live;
static IEngine engine={PTHREAD_MUTEX_INITIALIZER,PTHREAD_COND_INITIALIZER,NULL,false,false};
static int sceAudioOutOpenPort(int kind,int size,int rate,int mode) {
    assert(kind==1 && size==VITA_OUTPUT_FRAMES && rate==44100 && mode==1 && !live);
    return ++attempts==1?-1:(live=attempts);
}
static void sceAudioOutSetVolume(int port,int mask,int *volume) {
    assert(port==live && mask==3 && volume[0]==volume[1]);
}
static void IOutputMixExt_FillBuffer(int *itf,uint8_t *stream,unsigned n) {
    assert(*itf==42);
    if (!n) { assert(!live); ++maintenance; return; }
    assert(live && n==VITA_OUTPUT_BYTES);
    ++mixed;
    memset(stream,1,n);
}
static void sceKernelDelayThread(unsigned us) {
    assert(!live && us==6000);
    ++delays;
}
static int sceAudioOutOutput(int port,uint8_t *stream) {
    assert(port==live && stream[0]==1 && mixed==outputs+1);
    pthread_mutex_lock(&device);
    if (++outputs==1) { pthread_mutex_unlock(&device); return -1; }
    pthread_cond_signal(&device_ready);
    while (!finish_output) pthread_cond_wait(&device_ready,&device);
    pthread_mutex_unlock(&device);
    return 0;
}
static void sceAudioOutReleasePort(int port) {
    assert(port && port==live);
    live=0;
    ++released;
}
#include "vita_output.h"
static void *worker(void *context) {
    vita_playback(context,44100);
    return NULL;
}
int main(void) {
    COutputMix mix={{42}};
    for (int i=0;i<4;i++) {
        attempts=delays=mixed=maintenance=released=outputs=live=0;
        engine.mOutputMix=&mix;
        engine.mOutputStop=false;
        engine.mOutputRunning=true;
        pthread_t thread;
        pthread_mutex_lock(&device);
        finish_output=false;
        assert(!pthread_create(&thread,NULL,worker,&engine));
        while (outputs<2) pthread_cond_wait(&device_ready,&device);
        interface_lock_shared(&engine);
        finish_output=true;
        pthread_cond_signal(&device_ready);
        pthread_mutex_unlock(&device);
        vita_stop_playback(&engine);
        assert(!engine.mOutputRunning);
        interface_unlock_shared(&engine);
        assert(!pthread_join(thread,NULL));
        assert(!live && attempts==3 && released==2);
        assert(mixed==2 && maintenance==16 && delays==16);
    }
    return 0;
}
