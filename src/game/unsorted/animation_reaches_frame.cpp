/* armcc 5.04 b82 matched TU. */
/* FUN_005a9368 (0x5A9368): whether the animation reaches a frame in this step. Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063a3b8.h"

extern "C" {

s32 FUN_005a9368(Unk63A514* self, f32 frame, f32 updateRate) {
    f32 updateSpeed = self->playSpeed * updateRate;
    f32 curFrame = self->curFrame - updateSpeed;
    if (curFrame <= -1.0f) {
        curFrame += 1.0f;
        curFrame += self->endFrame;
    } else if (curFrame >= self->endFrame + 1.0f) {
        curFrame -= self->endFrame + 1.0f;
    }
    if ((frame == 0.0f) && (updateSpeed > 0.0f)) {
        frame = self->endFrame;
    }
    f32 diff = (curFrame + updateSpeed) - frame;
    if ((diff * updateSpeed >= 0.0f) && ((diff - updateSpeed) * updateSpeed < 0.0f)) {
        return true;
    }
    return false;
}
}
