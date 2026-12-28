/* armcc 5.04 b82 matched TU. */
/* FUN_001b6ba0 (0x1B6BA0): plays its button's animation for when it is shown or hidden, when it is the one playing.
 * FUN_001b6be4 (0x1B6BE4): plays its button's animation for when it is pressed, when it is not the one playing.
 * FUN_001b6c2c (0x1B6C2C): shows the last frame of the second animation.
 * Written from the game's code. */
#include "global.h"
#include "unk_1b6ba0.h"

extern "C" {

void FUN_001b6ba0(Unk1B6BA0* self, s32 arg1) {
    if (self->player != NULL && self->player->anim == self->anims[1]) {
        UiAnimPlayer_Play(self->player, self->anims[arg1 != 0 ? 2 : 0], 0, 0.0f);
    }
}

void FUN_001b6be4(Unk1B6BA0* self, s32 arg1) {
    if (self->player != NULL && self->player->anim != self->anims[1]) {
        UiAnimPlayer_Play(self->player, self->anims[arg1 != 0 ? 3 : 1], 0, 0.0f);
    }
}

void FUN_001b6c2c(Unk1B6BA0* self) {
    FUN_00191e88(self->player, self->anims[1], self->anims[1]->frameCount);
}
}
