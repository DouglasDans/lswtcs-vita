#pragma once
#include "vita_mix.h"

// One playback worker per engine. The engine lock protects the stop request
// and acknowledgement. No locks are held over device I/O or mixer callbacks.
static void vita_playback(IEngine *engine,int hz) {
    uint8_t buffers[SndFile_NUMBUFS][VITA_OUTPUT_BYTES] __attribute__((aligned(64)));
    unsigned index=0, retry=0;
    int port=-1;
    for (;;) {
        interface_lock_shared(engine);
        bool stop=engine->mOutputStop;
        COutputMix *mix=engine->mOutputMix;
        interface_unlock_shared(engine);
        if (stop) break;

        if (port<0 && !retry) {
            port=sceAudioOutOpenPort(SCE_AUDIO_OUT_PORT_TYPE_BGM,VITA_OUTPUT_FRAMES,
                                     hz,SCE_AUDIO_OUT_MODE_STEREO);
            if (port>=0) {
                int volume[]={32767,32767};
                sceAudioOutSetVolume(port,(SceAudioOutChannelFlag)(SCE_AUDIO_VOLUME_FLAG_L_CH |
                                     SCE_AUDIO_VOLUME_FLAG_R_CH),volume);
            } else retry=8;
        }
        uint8_t *stream=buffers[index];
        if (port<0) {
            // A zero-byte tick lets Stop, Clear and Destroy complete while
            // no audio port is available. Never advance the sample queue.
            if (mix) IOutputMixExt_FillBuffer(&mix->mOutputMixExt.mItf,stream,0);
            --retry;
            sceKernelDelayThread(6000);
            continue;
        }
        if (mix) IOutputMixExt_FillBuffer(&mix->mOutputMixExt.mItf,stream,VITA_OUTPUT_BYTES);
        else sceClibMemset(stream,0,VITA_OUTPUT_BYTES);
        if (sceAudioOutOutput(port,stream)<0) {
            sceAudioOutReleasePort(port);
            port=-1;
            retry=8;
        }
        index=(index+1)%SndFile_NUMBUFS;
    }
    if (port>=0) sceAudioOutReleasePort(port);
    interface_lock_exclusive(engine);
    engine->mOutputRunning=false;
    interface_cond_broadcast(engine);
    interface_unlock_exclusive(engine);
}

// Called with the engine locked. The condition wait releases that lock.
static void vita_stop_playback(IEngine *engine) {
    engine->mOutputStop=true;
    while (engine->mOutputRunning) interface_cond_wait(engine);
}
