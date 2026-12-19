/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Boss_01/z_boss_01.c.
 * Boss01_Jump. `this` is `self`. The skeleton update is FUN_004cfab0 and the two morphs are FUN_00515538
 * of index 17 (the falling slash) and index 15 (the crouch). The slash runs in state 4, and state 5 stores
 * 2 to unk_359. Landing also requires velocity.y < 0, saves the action, and sets the timer to 8 (mm's 5).
 * Both the slash and the landing clear skelAnime.unk_89.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/Boss_01/z_boss_01.h"

#define ODOLWA_SWORD_STATE_ACTIVE 1
#define ODOLWA_ANIM_FALLING_SLASH 17
#define ODOLWA_ANIM_CROUCH 15
#define NA_SE_EN_MIBOSS_JUMP2 0x100047C
#define NA_SE_EN_MIBOSS_SWORD_OLD 0x100099D

extern "C" {

#ifdef NON_MATCHING
// 27 off, two words shorter. The zero is kept in r5 and reused; the game materialises it before each store,
// and that extra register widens the push.
void Boss01_Jump(Boss01* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    Actor_PlaySfx(&self->actor, NA_SE_EN_MIBOSS_JUMP2);

    if (self->shouldPerformFallingSlash != 4) {
        Math_ApproachS(&self->actor.world.rot.y, self->actor.yawTowardsPlayer, 5, 0x1000);
    } else if ((self->actor.velocity.y < -5.0f) && (self->prevJumpVelocityY >= -5.0f)) {
        FUN_00515538(&self->skelAnime, (struct AnimationHeader*)ODOLWA_ANIM_FALLING_SLASH, self->animMorphFrames1);
        self->skelAnime.unk_89 = 0;
        Actor_PlaySfx(&self->actor, NA_SE_EN_MIBOSS_SWORD_OLD);
    }

    if ((self->actor.velocity.y < 0.0f) && (self->actor.world.pos.y < 40.0f)) {
        self->prevActionFunc = self->actionFunc;
        self->actionFunc = Boss01_JumpLand;
        FUN_00515538(&self->skelAnime, (struct AnimationHeader*)ODOLWA_ANIM_CROUCH, self->animMorphFrames1);
        self->skelAnime.unk_89 = 0;
        self->timers[0] = 8;
        self->landedFromJump = false;
    }

    CopyF32(&self->prevJumpVelocityY, &self->actor.velocity.y);
    self->swordAndShieldCollisionEnabled = true;
    self->afterimageSpawnFrameMask = 2;
    self->swordState = ODOLWA_SWORD_STATE_ACTIVE;
    if (self->shouldPerformFallingSlash == 5) {
        self->unk_359 = 2;
    }
}
#endif
}
