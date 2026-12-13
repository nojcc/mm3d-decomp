/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Pametfrog/z_en_pametfrog.c.
 * EnPametfrog_LookAround, with the water ripple and EnPametfrog_SetupJumpToLink inlined. `this` is `self`.
 * The jump starts with Animation_MorphToLoop of anim 13, morph -2, and clears unk_281; the bgm is FUN_0043f6b4.
 * EnPametfrog_RearOnSnapperRise steps the angle by 0x888 (mm's 0xCCC scaled by 2/3) and adds the sine
 * term before the Snapper's height.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/En_Pametfrog/z_en_pametfrog.h"

extern "C" {

#ifdef NON_MATCHING
// 27 words off, one short. The % 14 keeps its magic in r3 (the game uses ip) and a zero stays in r6, so the
// jump setup reuses it and stores the action function before the flag bytes.
static void EnPametfrog_IdleWaterEffects(EnPametfrog* self, PlayState* play) {
    Vec3f pos;

    if ((self->actor.depthInWater > 0.0f) && ((play->gameplayFrames % 14) == 0)) {
        CopyF32(&pos.x, &self->actor.world.pos.x);
        CopyF32(&pos.z, &self->actor.world.pos.z);
        pos.y = self->actor.world.pos.y + self->actor.depthInWater;
        EffectSsGRipple_Spawn(play, &pos, 150, 550, 0);
    }
}

static void EnPametfrog_SetupJumpToLink(EnPametfrog* self) {
    Animation_MorphToLoop(&self->skelAnime, GEKKO_ANIM_JUMP_FORWARD, -2.0f);
    self->unk_281 = 0;
    self->collider.acFlags |= AC_ON;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->actionFunc = EnPametfrog_JumpToLink;
}

void EnPametfrog_LookAround(EnPametfrog* self, PlayState* play) {
    EnPametfrog_IdleWaterEffects(self, play);
    Math_SmoothStepToS(&self->actor.world.rot.y, self->actor.yawTowardsPlayer, 5, 0x400, 0x80);
    self->actor.shape.rot.y = self->actor.world.rot.y;
    if (SkelAnime_Update(&self->skelAnime) && !Play_InCsMode(play)) {
        if (!self->unk_2AE) {
            FUN_0043f6b4(play, NA_BGM_MINI_BOSS);
            self->unk_2AE = true;
        }
        EnPametfrog_SetupJumpToLink(self);
    }
}
#endif

#ifdef NON_MATCHING
// 7 words off, one long. timer * 0x888 becomes shifts and a mask; the game multiplies the halfwords (smulbb).
// A single-use s16 of that product is 0 off, and its only reason would be to stop that reduction.
void EnPametfrog_SetupRearOnSnapper(EnPametfrog* self);

void EnPametfrog_RearOnSnapperRise(EnPametfrog* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    self->timer--;
    if (self->timer == 0) {
        EnPametfrog_SetupRearOnSnapper(self);
    } else {
        self->actor.world.pos.y =
            Math_SinU(self->timer * 0x888) * 100.0f + (((EnBigpamet*)self->actor.child)->unk_2AC + 46.0f);
    }
}
#endif
}
