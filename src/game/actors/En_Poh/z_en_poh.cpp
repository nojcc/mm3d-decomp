/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Poh/z_en_poh.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's skeleton calls
 * (FUN_004cfab0, FUN_004ab850 and FUN_004f7144), its scaled Rand_S16Offset (FUN_001f7488) and its play speed, 1.5
 * where mm's is 1. */
#include "game/actors/En_Poh/z_en_poh.h"

extern "C" {

#ifdef NON_MATCHING
// 2 words short: the game reads the play speed as a float through &skelAnime (add, vldr, vmov) where this loads its
// bits with one ldr.
void func_80B2D140(EnPoh* self, PlayState* play) {
    if (FUN_004cfab0(&self->skelAnime)) {
        self->unk_197 = 255;
        self->unk_190 = FUN_001f7488(700, 300);
        self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
        func_80B2CB60(self);
    } else if (FUN_004ab850(&self->skelAnime) > 10.0f) {
        self->unk_197 = (FUN_004ab850(&self->skelAnime) - 10.0f) * 0.05f * 255.0f;
    }

    if ((self->skelAnime.playSpeed < 0.5f) && (self->actor.xzDistToPlayer < 280.0f)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_STALKIDS_APPEAR);
        FUN_004f7144(&self->skelAnime, 1.5f);
    }
}
#endif

#ifdef NON_MATCHING
// 17 words off: the 0 that clears unk_281 and unk_18E is kept in r6 across both branches where the game sets r1 to
// 0 in each. MM3D clears unk_18E first in func_80B2D2C0, and resets the play speed to 1 and unk_281 as it flees, for
// 300 frames (mm's 200).
static void func_80B2D2C0(EnPoh* self) {
    self->unk_18E = 0;
    self->actor.speed = 0.0f;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->actor.hintId = TATL_HINT_ID_NONE;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    self->actionFunc = func_80B2D300;
}

static void func_80B2DAD0(EnPoh* self) {
    Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)5, -5.0f);
    self->skelAnime.playSpeed = 1.0f;
    self->unk_281 = 0;
    self->actor.speed = 5.0f;
    self->actor.world.rot.y = BINANG_ROT180(self->actor.shape.rot.y);
    self->colliderCylinder.base.acFlags |= AC_ON;
    self->unk_18E = 300;
    self->actionFunc = func_80B2DB44;
}

void func_80B2D07C(EnPoh* self, PlayState* play) {
    Math_StepToF(&self->actor.speed, 0.0f, 0.5f);
    if (FUN_004cfab0(&self->skelAnime)) {
        if (self->actor.colChkInfo.health != 0) {
            func_80B2DAD0(self);
        } else {
            func_80B2D2C0(self);
        }
    }
}
#endif
}
