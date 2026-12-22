/* armcc 5.04 b82 matched TU. */
/* FUN_005a9368 (0x5A9368): whether the animation reaches a frame in this step. Written from the game's code. */
#include "global.h"

struct Unk5A9368 {
    /* 0x00 */ char unk_00[0x40];
    /* 0x40 */ f32 animLength;
    /* 0x44 */ f32 playSpeed;
    /* 0x48 */ f32 curFrame;
}; // size = 0x4C

extern "C" {

s32 FUN_005a9368(Unk5A9368* self, f32 frame, f32 updateRate) {
    f32 updateSpeed = self->playSpeed * updateRate;
    f32 curFrame = self->curFrame - updateSpeed;
    if (curFrame <= -1.0f) {
        curFrame += 1.0f;
        curFrame += self->animLength;
    } else if (curFrame >= self->animLength + 1.0f) {
        curFrame -= self->animLength + 1.0f;
    }
    if ((frame == 0.0f) && (updateSpeed > 0.0f)) {
        frame = self->animLength;
    }
    f32 diff = (curFrame + updateSpeed) - frame;
    if ((diff * updateSpeed >= 0.0f) && ((diff - updateSpeed) * updateSpeed < 0.0f)) {
        return true;
    }
    return false;
}
}
