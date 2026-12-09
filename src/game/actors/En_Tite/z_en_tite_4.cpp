/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Tite/z_en_tite.c: func_80894BC8,
 * func_8089408C, func_808945EC and func_80895E28, with mm's D_80896B3C and D_80896B40. func_80894BC8 calls
 * func_8089484C (z_en_tite.cpp) and func_80893ED4 (z_en_tite_3.cpp) out of line, which those units would inline, so
 * these sit in a unit of their own. func_80893ADC is static: MM3D inlines it. MM3D inlines func_808945EC into
 * func_80895E28 and keeps its out-of-line copy. Bodies as mm's but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d, and func_80894BC8, which loops object_tite_Anim_0012E4 once the animation func_80894B2C
 * (z_en_tite.cpp) plays ends, and goes on only while that loop plays (mm has neither). D_80896B44 is built by a
 * constructor at start-up (Vec3fCtor; the file's static constructor, docs/compiler.md). */
#include "game/actors/En_Tite/z_en_tite.h"

extern "C" {

static Color_RGBA8 D_80896B3C = { 250, 250, 250, 255 };
static Color_RGBA8 D_80896B40 = { 180, 180, 180, 255 };
static Vec3fCtor D_80896B44(0.0f, 0.45f, 0.0f);

static s32 func_80893ADC(EnTite* self) {
    if ((self->actor.params == ENTITE_MINUS_2) && (self->actor.bgCheckFlags & BGCHECKFLAG_WATER)) {
        return true;
    }
    return false;
}

void func_80894BC8(EnTite* self, PlayState* play) {
    Math_SmoothStepToF(&self->actor.speed, 0.0f, 1.0f, 0.5f, 0.0f);
    if (SkelAnime_Update(&self->skelAnime)) {
        Animation_MorphToLoop(&self->skelAnime, ENTITE_ANIM_0012E4, 4.0f);
    }
    if (func_80893ADC(self) && (self->actor.velocity.y <= 0.0f)) {
        self->actor.gravity = 0.0f;
        self->actor.velocity.y = 0.0f;
        self->actor.world.pos.y += self->actor.depthInWater - 1.0f;
    }

    if (self->actor.bgCheckFlags & BGCHECKFLAG_WATER_TOUCH) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_TEKU_LAND_WATER2);
    } else {
        func_80893BCC(self, play);
    }

    if ((self->actor.speed == 0.0f) && ((self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) || func_80893ADC(self)) &&
        (self->skelAnime.animation == ENTITE_ANIM_0012E4)) {
        self->actor.world.rot.y = self->actor.shape.rot.y;
        self->collider.base.acFlags |= AC_ON;
        if ((Player_GetMask(play) == PLAYER_MASK_STONE) ||
            (((self->actor.xzDistToPlayer > 450.0f) || (self->actor.playerHeightRel > 80.0f)) &&
             (ABS_ALT(self->actor.shape.rot.x) < 4000) && (ABS_ALT(self->actor.shape.rot.z) < 4000))) {
            func_80893ED4(self);
        } else if ((self->actor.xzDistToPlayer < 180.0f) && (self->actor.playerHeightRel <= 80.0f) &&
                   Actor_IsFacingPlayer(&self->actor, 0x1770)) {
            func_80893A9C(self, play);
        } else {
            func_8089484C(self);
        }
    }
}

void func_8089408C(EnTite* self, PlayState* play) {
    FUN_0050f550(&self->skelAnime, ENTITE_ANIM_0004F8);
    if (!func_80893ADC(self)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_TEKU_JUMP);
    } else {
        self->actor.world.pos.y += self->actor.depthInWater;
        Actor_PlaySfx(&self->actor, NA_SE_EN_TEKU_JUMP_WATER);
    }

    if (self->actor.shape.yOffset < 0.0f) {
        s32 i;
        Vec3f sp70;
        Vec3f sp64;

        sp64.y = 3.0f;
        self->actor.shape.yOffset = 0.0f;

        for (i = 0; i < 4; i++) {
            sp64.x = 2.0f * Math_SinS(self->actor.shape.rot.y);
            sp64.z = 2.0f * Math_CosS(self->actor.shape.rot.y);
            sp70.x = self->actor.world.pos.x + (12.5f * sp64.x);
            sp70.y = self->actor.world.pos.y + 15.0f;
            sp70.z = self->actor.world.pos.z + (12.5f * sp64.z);
            func_800B0DE0(play, &sp70, &sp64, &D_80896B44, &D_80896B3C, &D_80896B40, 500, 50);
            self->actor.shape.rot.y += 0x4000;
        }

        self->actor.shape.rot.y = self->actor.yawTowardsPlayer;
        self->actor.world.rot.y = self->actor.shape.rot.y;
        self->actor.shape.shadowDraw = ActorShadow_DrawCircle;
        self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
        self->actor.velocity.y = 10.0f;
    } else {
        self->actor.velocity.y = 8.0f;
    }

    self->actor.bgCheckFlags &=
        ~(BGCHECKFLAG_GROUND | BGCHECKFLAG_GROUND_TOUCH | BGCHECKFLAG_WATER | BGCHECKFLAG_WATER_TOUCH);
    self->actor.gravity = -1.0f;
    self->actor.speed = 4.0f;
    self->actionFunc = func_808942B4;
}

void func_808945EC(EnTite* self) {
    FUN_00512ba4(&self->skelAnime, ENTITE_ANIM_000A14);
    self->actor.speed = 0.0f;
    self->actor.velocity.y = 0.0f;
    self->actionFunc = func_80894638;
}

void func_80895E28(EnTite* self, PlayState* play) {
    Vec3f sp44;
    Vec3f sp38;
    s16 sp36;

    SkelAnime_Update(&self->skelAnime);
    self->actor.shape.rot.y += 0x1E00;

    sp44.x = self->actor.world.pos.x + Math_SinS(self->actor.shape.rot.y) * 25.0f;
    sp44.y = self->actor.world.pos.y + 15.0f;
    sp44.z = self->actor.world.pos.z + Math_CosS(self->actor.shape.rot.y) * 25.0f;

    sp36 = BINANG_SUB(self->actor.shape.rot.y, 0x4000);

    sp38.x = 2.0f * Math_SinS(sp36);
    sp38.y = 3.0f;
    sp38.z = 2.0f * Math_CosS(sp36);

    func_800B0DE0(play, &sp44, &sp38, &D_80896B44, &D_80896B3C, &D_80896B40, 500, 50);

    sp44.x = (2.0f * self->actor.world.pos.x) - sp44.x;
    sp44.z = (2.0f * self->actor.world.pos.z) - sp44.z;
    sp38.x *= -1.0f;
    sp38.z *= -1.0f;

    func_800B0DE0(play, &sp44, &sp38, &D_80896B44, &D_80896B3C, &D_80896B40, 500, 50);

    if (Math_StepToF(&self->actor.shape.yOffset, 0.0f, 200.0f)) {
        self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
        self->actor.world.rot.y = self->actor.shape.rot.y;
        self->collider.base.acFlags |= AC_ON;
        func_808945EC(self);
    }
}
}
