/* armcc 5.04 b82 matched TU. */
/* FUN_00379554 (0x379554): starts its last animation, then either follows the player at 110 or turns to its shape's
 * heading. It's mm's EnPoSisters_SetupSpinBackToVisible. Written from the game's code. */
#include "game/actors/En_Po_Sisters/z_en_po_sisters.h"

extern "C" {

void FUN_00379554(EnPoSisters* self, PlayState* play) {
    FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)5, 1.5f, 0.0f,
                 FUN_00240c0c(&self->skelAnime, (struct AnimationHeader*)5), ANIMMODE_ONCE, -3.0f);
    if (self->unk_288 == 0) {
        self->megDistToPlayer = 110.0f;
        FUN_004196cc(self, play);
        self->color.a = 0;
        self->actor.draw = FUN_004ba8b8;
    } else {
        self->actor.world.rot.y = self->actor.shape.rot.y;
    }
    self->actor.speed = 0.0f;
    self->spinInvisibleTimer = 23;
    Actor_PlaySfx(&self->actor, 0x10004DB);
    self->poSisterFlags &= ~POE_SISTERS_FLAG_CHECK_AC;
    self->actionFunc = FUN_00270570;
}
}
