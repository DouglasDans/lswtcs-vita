#pragma once

// PreDestroy holds the player mutex. FillBuffer locks the mix before the
// player. Never wait for the mix here. When busy, the original condition
// wait releases the player mutex so the mixer can finish the handshake.
static inline bool try_release_drained(CAudioPlayer *player, COutputMix *mix)
{
    Track *track = player->mTrack;
    if (!track || !mix || player->mDestroyRequested ||
        player->mBufferQueue.mClearRequested || player->mBufferQueue.mState.count)
        return false;
    if (pthread_mutex_trylock(&mix->mObject.mMutex) != 0)
        return false;

    IOutputMixExt *output = &mix->mOutputMixExt;
    bool released = false;
    for (unsigned i = 0; i < MAX_TRACK; ++i) {
        if (&output->mTracks[i] != track) continue;
        const unsigned bit = 1u << i;
        if (output->mDestroyRequested || !(output->mActiveMask & bit) ||
            track->mAudioPlayer != player || track->mAvail ||
            track->mBufferQueue != &player->mBufferQueue) break;
        track->mAudioPlayer = NULL;
        track->mBufferQueue = NULL;
        track->mReader = NULL;
        output->mActiveMask &= ~bit;
        player->mTrack = NULL;
        released = true;
        break;
    }
    pthread_mutex_unlock(&mix->mObject.mMutex);
    return released;
}
