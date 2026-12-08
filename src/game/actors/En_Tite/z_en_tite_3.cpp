/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Tite/z_en_tite.c: func_80894E0C, which
 * calls func_8089484C (z_en_tite.cpp) and func_80893A9C (z_en_tite_2.cpp) out of line, so it sits in a unit of its own.
 * func_80893ADC, func_80893E54 and func_808955E4 are static: MM3D inlines them. func_80893ED4 is defined here too:
 * MM3D inlines it into func_80894E0C and keeps its out-of-line copy, which z_en_tite.cpp's func_80894454 calls. Bodies
 * as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and func_80893ED4's Rand_S16Offset, which is
 * FUN_001f7488. func_80895640, mm's, inlines func_80893ED4 too. */
#include "game/actors/En_Tite/z_en_tite.h"

extern "C" {

static s32 func_80893ADC(EnTite* self) {
    if ((self->actor.params == ENTITE_MINUS_2) && (self->actor.bgCheckFlags & BGCHECKFLAG_WATER)) {
        return true;
    }
    return false;
}

static void func_80893E54(EnTite* self, PlayState* play) {
    if (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX) {
        self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FIRE;
        self->collider.base.colMaterial = COL_MATERIAL_HIT6;
        self->drawDmgEffAlpha = 0.0f;
        Actor_SpawnIceEffects(play, &self->actor, self->bodyPartsPos, ENTITE_BODYPART_MAX, 2, 0.2f, 0.2f);
        self->actor.flags |= ACTOR_FLAG_HOOKSHOT_PULLS_ACTOR;
    }
}

void func_80893ED4(EnTite* self) {
    Animation_MorphToLoop(&self->skelAnime, ENTITE_ANIM_0012E4, 4.0f);
    self->unk_2BC = FUN_001f7488(15, 30);
    self->actor.speed = 0.0f;
    self->actionFunc = func_80893F30;
}

static void func_808955E4(EnTite* self) {
    self->unk_2B9 = 0;
    self->actor.velocity.y = 13.0f;
    Actor_PlaySfx(&self->actor, NA_SE_EN_LAST1_GROW_HEAD);
    self->actor.bgCheckFlags &= ~BGCHECKFLAG_GROUND;
    self->collider.base.acFlags &= ~AC_ON;
    self->actionFunc = func_80895640;
}

void func_80894E0C(EnTite* self, PlayState* play) {
    if (self->unk_2BC != 0) {
        self->unk_2BC--;
    }

    if ((func_80893ADC(self) != 0) && (self->actor.velocity.y <= 0.0f)) {
        self->actor.gravity = 0.0f;
        self->actor.velocity.y = 0.0f;
        self->actor.world.pos.y += self->actor.depthInWater;
    }

    if (self->actor.bgCheckFlags & BGCHECKFLAG_WATER_TOUCH) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_TEKU_LAND_WATER2);
    } else {
        func_80893BCC(self, play);
    }

    if (self->unk_2BC == 0) {
        func_80893E54(self, play);
        if (self->actor.colChkInfo.health == 0) {
            func_80895020(self, play);
        } else if (self->unk_2B9 != 0) {
            func_808955E4(self);
        } else if ((Player_GetMask(play) == PLAYER_MASK_STONE) ||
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

void func_80895640(EnTite* self, PlayState* play) {
    Math_ScaledStepToS(&self->actor.shape.rot.z, 0, 0xFA0);
    SkelAnime_Update(&self->skelAnime);
    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        self->collider.base.acFlags |= AC_ON;
        self->actor.shape.yOffset = 0.0f;
        func_80893BCC(self, play);
        func_80893ED4(self);
    }
}
}
