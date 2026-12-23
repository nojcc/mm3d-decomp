/* armcc 5.04 b82 matched TU. */
/* FUN_003ece6c (0x3ECE6C): sets the scale's x to 0.1f unless the switch at +0x215 is set, and returns true.
 * FUN_003887c4 (0x3887C4): stops the actor's drawing while the switch at +0x215 is set, sets the scale to 0.1f and
 * returns true. Written from the game's code. */
#include "global.h"

typedef struct Unk3ECE6C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x1D];
    /* 0x215 */ u8 switchFlag;
} Unk3ECE6C;

extern "C" {

s32 FUN_003ece6c(Unk3ECE6C* self, PlayState* play) {
    if (!Flags_GetSwitch(play, self->switchFlag)) {
        self->actor.scale.x = 0.1f;
    }
    return true;
}

s32 FUN_003887c4(Unk3ECE6C* self, PlayState* play) {
    if (Flags_GetSwitch(play, self->switchFlag)) {
        self->actor.draw = NULL;
    }
    Actor_SetScale(&self->actor, 0.1f);
    return true;
}
}
