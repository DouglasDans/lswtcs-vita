/*
 * Copyright (C) 2010 The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

// VitaLab per-engine playback and shutdown.
#include "sles_allinclusive.h"
#include <vitasdk.h>
#include "vita_output.h"

static int audioThread(unsigned int args, void *arg) {
    (void)args;
    IEngine *engine;
    memcpy(&engine,arg,sizeof engine);
    vita_playback(engine,&_opensles_user_freq!=NULL ? _opensles_user_freq : 44100);
    return sceKernelExitDeleteThread(0);
}

bool SDL_open(IEngine *engine) {
    SceUID thread=sceKernelCreateThread("OpenSLES Playback",audioThread,0x10000100,0x10000,0,0,NULL);
    if (thread<0) return false;
    engine->mOutputStop=false;
    engine->mOutputRunning=true;
    if (sceKernelStartThread(thread,sizeof engine,&engine)<0) {
        engine->mOutputRunning=false;
        sceKernelDeleteThread(thread);
        return false;
    }
    return true;
}

void SDL_close(IEngine *engine) {
    vita_stop_playback(engine);
}
