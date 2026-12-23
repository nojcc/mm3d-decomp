/* armcc 5.04 b82 matched TU. */
/* FUN_002fccc4 (0x2FCCC4): starts the animation 5 or 60 and FUN_00559838, for 200 frames. FUN_002f77e4 (0x2F77E4):
 * as mm's EnKnight_TelegraphHeavyAttack: turns to the player, then starts the heavy attack. Written from the game's
 * code. */
#include "global.h"
#include "game/actors/En_Knight/z_en_knight.h"
#include "z3Dregs.h"

extern "C" {

void FUN_002fccc4(Actor* thisx) {
    EnKnight* self = (EnKnight*)thisx;
    s32 animIndex = 60;

    if (self->unk_10C4) {
        animIndex = 5;
    }
    FUN_00515538(&self->skelAnime, (struct AnimationHeader*)animIndex, 0.0f);
    self->skelAnime.curFrame = 19.0f;
    self->actionFunc = FUN_00559838;
    self->subAction = 0;
    self->timers[1] = (KREG(77) + 200) * 3.0f * 0.5f + 0.5f;
    thisx->flags |= 1;
}

static inline void EnKnight_SetupHeavyAttack(EnKnight* self) {
    s32 animIndex = 97;

    if (self->unk_10C4) {
        animIndex = 42;
    }
    FUN_00515538(&self->skelAnime, (struct AnimationHeader*)animIndex, 0.0f);
    self->animEndFrame = FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)animIndex);
    self->actionFunc = FUN_002a3b70;
}

void FUN_002f77e4(struct Unk334D28* thisx, PlayState* play) {
    EnKnight* self = (EnKnight*)thisx;

    FUN_004cfab0(&self->skelAnime);
    Math_ApproachS(&self->actor.world.rot.y, self->yawToPlayer, 2, 0x500);
    if (self->timers[0] == 0) {
        EnKnight_SetupHeavyAttack(self);
    }
    Math_ApproachZeroF(&self->actor.speed, 1.0f, 1.0f);
}
}
