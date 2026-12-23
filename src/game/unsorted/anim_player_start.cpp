/* armcc 5.04 b82 matched TU. */
/* FUN_00179e40 (0x179E40): sets an animation player up: no animation, frame 0 and speed 1. Written from the game's
 * code. */
#include "global.h"

extern "C" {

void FUN_00179e40(UiAnimPlayer* self) {
    self->anim = NULL;
    self->mode = 0;
    UiAnimPlayer_SetFrame(self, 0.0f);
    self->playing = 0;
    self->speed = 1.0f;
    self->unk_0A = 1;
}
}
