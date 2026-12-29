/* armcc 5.04 b82 matched TU. */
/* FUN_00513630 (0x513630): sets the actor up with animation 6 when a play flag is 2. Written from the game's code. */
#include "global.h"
#include "game/actors/En_Invadepoh/z_en_invadepoh.h"

extern "C" {

void FUN_00513630(Actor* thisx, PlayState* play) {
    EnInvadepoh* self = (EnInvadepoh*)thisx;
    if (play->unk_10EF4 == 2) {
        thisx->update = FUN_004e2d64;
        thisx->draw = (ActorFunc)FUN_004e29b0;
        thisx->flags |= 1;
        Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)6, -6.0f);
        self->timer = FUN_001f7488(50, 80);
        self->actionFunc = FUN_003ea8b0;
    }
}
}
