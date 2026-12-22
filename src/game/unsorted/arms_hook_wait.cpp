/* armcc 5.04 b82 matched TU. */
/* FUN_0025839c (0x25839C): mm's ArmsHook_Wait: once it has no parent, fires at speed 20 for 39 frames with the player
 * as its parent. Written from the game's code. */
#include "global.h"

typedef struct Unk25839C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xDE];
    /* 0x2D6 */ s16 timer;
    /* 0x2D8 */ void (*actionFunc)(struct Unk25839C*, PlayState*);
} Unk25839C;

extern "C" {

void FUN_0025839c(Unk25839C* self, PlayState* play) {
    if (self->actor.parent == NULL) {
        self->actionFunc = FUN_0057fc40;
        Actor_SetSpeeds(&self->actor, 20.0f);
        self->actor.parent = &FUN_002f3c4c(play)->actor;
        self->timer = 39;
    }
}
}
