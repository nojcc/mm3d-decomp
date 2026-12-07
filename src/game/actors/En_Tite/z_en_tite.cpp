/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Tite/z_en_tite.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d.
 * func_80893ADC, func_80893B10 and func_80893B70 are static: MM3D inlines them. */
#include "game/actors/En_Tite/z_en_tite.h"

extern "C" {

static s32 func_80893B10(EnTite* self) {
    Math_StepToF(&self->actor.velocity.y, 0.0f, 2.0f);
    return Math_StepToF(&self->actor.world.pos.y, (self->actor.world.pos.y + self->actor.depthInWater) - 1.0f, 2.0f);
}

static void func_80893B70(EnTite* self) {
    if (self->actor.params == ENTITE_MINUS_2) {
        if (self->actor.bgCheckFlags & BGCHECKFLAG_WATER) {
            self->actor.gravity = 0.0f;
            func_80893B10(self);
        } else {
            self->actor.gravity = -1.0f;
        }
    }
}

void func_80894024(EnTite* self, PlayState* play) {
    if (SkelAnime_Update(&self->skelAnime)) {
        func_8089408C(self, play);
    } else {
        func_80893B70(self);
        Math_ScaledStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0x3E8);
        self->actor.world.rot.y = self->actor.shape.rot.y;
    }
}

void func_80894454(EnTite* self, PlayState* play) {
    if (SkelAnime_Update(&self->skelAnime)) {
        if ((Player_GetMask(play) == PLAYER_MASK_STONE) || (self->actor.xzDistToPlayer > 450.0f) ||
            (self->actor.playerHeightRel > 80.0f)) {
            func_80893ED4(self);
        } else if (!Actor_IsFacingPlayer(&self->actor, 0x2328)) {
            func_808945EC(self);
        } else {
            func_80893A9C(self, play);
        }
    } else {
        Math_ScaledStepToS(&self->actor.world.rot.y, self->actor.yawTowardsPlayer, 0x5DC);
        func_80893B70(self);
    }
}
static s32 func_80893ADC(EnTite* self) {
    if ((self->actor.params == ENTITE_MINUS_2) && (self->actor.bgCheckFlags & BGCHECKFLAG_WATER)) {
        return true;
    }
    return false;
}

void func_8089484C(EnTite* self) {
    FUN_00515538(&self->skelAnime, ENTITE_ANIM_000C70, -3.0f);
    if (self->actionFunc != func_80894910) {
        self->unk_2B8 = Rand_S16Offset(1, 3);
    }
    self->actor.velocity.y = 9.5f;
    self->actor.gravity = -1.0f;
    self->actor.speed = 4.0f;
    if (func_80893ADC(self)) {
        self->actor.world.pos.y += self->actor.depthInWater;
        Actor_PlaySfx(&self->actor, NA_SE_EN_TEKU_JUMP_WATER);
    } else {
        Actor_PlaySfx(&self->actor, NA_SE_EN_TEKU_JUMP);
    }
    self->actionFunc = func_80894910;
}
}
