/* armcc 5.04 b82 matched TU. */
/* FUN_002a8bc4 (0x2A8BC4): at frame 14 of its animation plays a sound and starts to move, and at the end changes to
 * animation 17; under water it loses its gravity and calls FUN_00309e28. Written from the game's code: no counterpart
 * in mm was found. */
#include "game/actors/Boss_03/z_boss_03.h"

extern "C" {

void FUN_002a8bc4(Boss03* self, PlayState* play) {
    if (self->unk_A18 & 1) {
        if (FUN_004cfac0(&self->skelAnime, 14.0f, 2.0f / 3.0f)) {
            self->unk_A18 |= 2;
            Actor_PlaySfx(&self->actor, 0x10009D1);
        } else if (FUN_004cfac0(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3.0f)) {
            FUN_00548bec(self, 17);
            self->unk_A18 &= ~1;
        }
    }

    if (self->unk_A18 & 2) {
        Math_ApproachF(&self->actor.speed, 25.0f, 0.5f, 10.0f);
        Actor_MoveWithGravity(&self->actor);
    }

    if (self->actor.world.pos.y < self->waterHeight) {
        self->actor.gravity = 0.0f;
        FUN_00309e28(self, play, 1, -1);
    }
}
}
