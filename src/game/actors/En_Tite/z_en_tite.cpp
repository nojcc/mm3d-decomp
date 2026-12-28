/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Tite/z_en_tite.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d.
 * func_80893ADC, func_80893B10 and func_80893B70 are static: MM3D inlines them, as it does func_80893A18,
 * func_80893A34 and func_808956FC, static too. func_80895738 sets unk_2BC to 150 on landing (mm's 100, 20 to 30
 * frames a second), turns by 2/3 of mm's step a frame, and func_808956FC sets the upward velocity before clearing
 * BGCHECKFLAG_GROUND, where mm clears it first. func_80894910 declares sp34 in the block that uses it.
 * func_80894414, func_8089452C and func_80894B2C are static: MM3D inlines them into func_808942B4. func_80894B2C
 * plays animation 3 (ENTITE_ANIM_3) with FUN_00515538 and a 4-frame morph where mm loops object_tite_Anim_0012E4
 * (func_80894BC8, z_en_tite_4.cpp, loops it once that ends), and calls FUN_0048aee8, mm's func_800BE568.
 * FUN_00369758 is mm's EnTite_Destroy, by the destroy slot of the actor's profile at 0x685F20 (named FUN_: other
 * functions share its code shape). MM3D's also frees the skeleton (FUN_001fd148, 0x36977C). */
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

static s32 func_80893A34(EnTite* self, PlayState* play) {
    if ((self->actor.params == ENTITE_MINUS_2) && (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) &&
        (SurfaceType_GetFloorType(&play->colCtx, self->actor.floorPoly, self->actor.floorBgId) == FLOOR_TYPE_5)) {
        return true;
    }
    return false;
}

static void func_80893A18(EnTite* self) {
    self->collider.base.colMaterial = COL_MATERIAL_HIT6;
    self->collider.base.acFlags &= ~AC_HARD;
}

static void func_808956FC(EnTite* self) {
    self->unk_2BC = -1;
    self->actor.velocity.y = 7.5f;
    self->actor.bgCheckFlags &= ~BGCHECKFLAG_GROUND;
    func_80893A18(self);
}

void func_80895738(EnTite* self, PlayState* play) {
    func_80893BCC(self, play);
    if (self->collider.base.atFlags & AT_HIT) {
        self->collider.base.atFlags &= ~AT_HIT;
        self->actor.world.rot.y = BINANG_ROT180(self->actor.yawTowardsPlayer);
        if (self->collider.base.atFlags & AT_BOUNCED) {
            func_808956FC(self);
        }
    } else if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
        self->actor.world.rot.y = BINANG_SUB((self->actor.wallYaw * 2) - self->actor.world.rot.y, 0x8000);
    }

    if (self->unk_2BC == -1) {
        Math_StepToF(&self->actor.speed, 0.0f, 0.3f);
        if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
            self->actor.world.rot.y = self->actor.shape.rot.y;
            func_80893ED4(self);
            self->unk_2BC = 150;
        }
    } else if (self->unk_2BC > 0) {
        self->unk_2BC--;
        Math_StepToF(&self->actor.speed, 10.0f, 0.3f);
        self->actor.flags |= ACTOR_FLAG_SFX_FOR_PLAYER_BODY_HIT;
        CollisionCheck_SetAT(play, &play->colChkCtx, &self->collider.base);
        if (!func_80893A34(self, play)) {
            self->unk_2BC = 0;
        }
    } else if ((self->unk_2BC == 0) && Math_StepToF(&self->actor.speed, 0.0f, 0.3f)) {
        self->actor.world.rot.y = self->actor.shape.rot.y;
        func_80893A18(self);
        if ((Player_GetMask(play) == PLAYER_MASK_STONE) || (self->actor.xzDistToPlayer > 450.0f) ||
            (self->actor.playerHeightRel > 80.0f)) {
            func_80893ED4(self);
        } else if (!Actor_IsFacingPlayer(&self->actor, 0x2328)) {
            func_808945EC(self);
        } else {
            func_80893A9C(self, play);
        }
    }
    self->actor.shape.rot.y += TRUNCF_BINANG(self->actor.speed * 768.0f * 2.0f / 3.0f);
}

void func_80894910(EnTite* self, PlayState* play) {
    Math_SmoothStepToF(&self->actor.speed, 0.0f, 0.1f, 1.0f, 0.0f);
    SkelAnime_Update(&self->skelAnime);
    if (self->actor.bgCheckFlags & BGCHECKFLAG_WATER_TOUCH) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_TEKU_LAND_WATER);

        if (func_80893ADC(self)) {
            Vec3f sp34;

            Math_Vec3f_Copy(&sp34, &self->actor.world.pos);
            sp34.y += self->actor.depthInWater;
            self->actor.velocity.y *= 0.75f;
            EffectSsGRipple_Spawn(play, &sp34, 0, 500, 0);
        }
    } else {
        func_80893BCC(self, play);
    }

    if (((self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) ||
         (func_80893ADC(self) && (self->actor.depthInWater > 0.0f))) &&
        (self->actor.velocity.y <= 0.0f)) {
        self->actor.speed = 0.0f;
        Math_ScaledStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0xFA0);
        self->actor.world.rot.y = self->actor.shape.rot.y;

        if (func_80893ADC(self)) {
            self->actor.gravity = 0.0f;
            if (!func_80893B10(self)) {
                return;
            }
        }

        if ((Player_GetMask(play) == PLAYER_MASK_STONE) || (self->actor.xzDistToPlayer > 450.0f) ||
            (self->actor.playerHeightRel > 80.0f)) {
            func_80893ED4(self);
        } else if ((self->actor.xzDistToPlayer <= 180.0f) && (self->actor.playerHeightRel <= 80.0f)) {
            func_808945EC(self);
        } else {
            func_8089484C(self);
        }
    } else {
        Math_ScaledStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0x3E8);
    }
}

static void func_80894414(EnTite* self) {
    FUN_0050f550(&self->skelAnime, ENTITE_ANIM_00069C);
    self->actionFunc = func_80894454;
}

static void func_8089452C(EnTite* self, PlayState* play) {
    Vec3f sp2C;

    Math_Vec3f_Copy(&sp2C, &self->actor.world.pos);
    sp2C.y += self->actor.depthInWater;
    self->actor.velocity.y *= 0.75f;
    EffectSsGRipple_Spawn(play, &sp2C, 0, 500, 0);
    Actor_PlaySfx(&self->actor, NA_SE_EN_TEKU_LAND_WATER);
    self->actionFunc = func_808945B4;
}

static void func_80894B2C(EnTite* self) {
    FUN_00515538(&self->skelAnime, ENTITE_ANIM_3, 4.0f);
    self->actor.speed = -6.0f;
    self->actor.gravity = -1.0f;
    if (self->collider.base.ac != NULL) {
        FUN_0048aee8(&self->actor, &self->collider);
    } else {
        self->actor.world.rot.y = BINANG_ROT180(self->actor.yawTowardsPlayer);
    }
    self->actor.world.rot.y += 0x8000;
    self->actionFunc = func_80894BC8;
}

void func_808942B4(EnTite* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    if (((self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) ||
         (func_80893ADC(self) && (self->actor.depthInWater > 0.0f))) &&
        (self->actor.velocity.y <= 0.0f)) {
        self->actor.speed = 0.0f;
        self->collider.base.atFlags &= ~AT_HIT;
        if (!func_80893ADC(self)) {
            func_80893BCC(self, play);
            func_80894414(self);
        } else {
            self->actor.gravity = 0.0f;
            if (self->actor.velocity.y < -8.0f) {
                func_8089452C(self, play);
            } else {
                self->actor.velocity.y = 0.0f;
                Actor_PlaySfx(&self->actor, NA_SE_EN_TEKU_LAND_WATER2);
                func_80894414(self);
            }
        }
    } else if (!(self->collider.base.atFlags & AT_HIT)) {
        self->actor.flags |= ACTOR_FLAG_SFX_FOR_PLAYER_BODY_HIT;
        CollisionCheck_SetAT(play, &play->colChkCtx, &self->collider.base);
    } else {
        self->collider.base.atFlags &= ~AT_HIT;
        func_80894B2C(self);
    }
}

void FUN_00369758(Actor* thisx, PlayState* play) {
    EnTite* self = (EnTite*)thisx;

    Collider_DestroySphere(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
}
}
