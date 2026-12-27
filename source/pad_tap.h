#pragma once
#include <stdint.h>
#include <stdbool.h>
#include <stdatomic.h>
#include "utils/gamepad.h"

enum {
    TAP_ACTIONS=GAMEPAD_JUMP|GAMEPAD_ACTION|GAMEPAD_SPECIAL|GAMEPAD_TAG|
                GAMEPAD_L1|GAMEPAD_L2|GAMEPAD_R1|GAMEPAD_R2,
    TAP_MAX_US=200000
};

// A single producer polls the Vita faster than the game's Update call.
// Remember only an isolated down edge until the next physical pad read.
// Leave chords, held keys, navigation and system buttons to the game.
typedef struct {
    atomic_uint edges;
    uint32_t previous, last_read;
    uintptr_t actor;
} PadTaps;

static inline void pad_tap_press(PadTaps *t,unsigned bits) {
    atomic_fetch_or_explicit(&t->edges,bits,memory_order_release);
}

static inline unsigned pad_tap_sample(PadTaps *t,unsigned raw,unsigned edges,
                                      uintptr_t actor,uint32_t now) {
    unsigned result=raw;
    if (actor && t->actor==actor && now-t->last_read<=TAP_MAX_US &&
        (edges&TAP_ACTIONS) && !(edges&(edges-1)) &&
        !((raw|t->previous)&(TAP_ACTIONS|GAMEPAD_START|GAMEPAD_SELECT)))
        result|=edges;
    t->actor=actor;
    t->previous=result;
    t->last_read=now;
    return result;
}

// A picker key identifies one stable menu slot and selection phase.
// Circle is Special in the Vita mapping, including during the undo window.
static inline unsigned picker_tap_sample(PadTaps *t,unsigned raw,unsigned edges,
                                         uintptr_t key,bool pending,uint32_t now) {
    if (raw || t->previous || (edges!=GAMEPAD_SPECIAL && (pending || edges!=GAMEPAD_JUMP)))
        edges=0;
    return pad_tap_sample(t,raw,edges,key,now);
}
