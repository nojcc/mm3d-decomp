/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Peehat/z_en_peehat.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: func_808982E0 is\n *
 * static (MM3D inlines it), unk_2B4 steps by unk_2B2 times 2/3 rounded (STEP_30FPS), the timers are 60 and 15 (mm's
 * 40\n * and 10), the turn on an OC hit is 0x1555 (0x2000 times 2/3) while the turn on an AT hit stays 0x2000, and\n *
 * func_800B3030 takes an extra argument (11). */
#include "game/actors/En_Peehat/z_en_peehat.h"

extern "C" {

static void func_808982E0(EnPeehat* self) {
    FUN_00515538(&self->skelAnime, OBJECT_PH_ANIM_000844, -4.0f);
    self->actor.speed = -9.0f;
    self->actor.world.rot.y = self->actor.yawTowardsPlayer;
    self->actionFunc = func_80898338;
}

void func_80897A94(EnPeehat* self, PlayState* play) {
    s32 pad;

    if ((self->actor.parent != NULL) && (self->actor.parent->update == NULL)) {
        self->actor.parent = NULL;
    }

    if ((self->actor.world.pos.y - self->actor.floorHeight) >= 70.0f) {
        Math_StepToF(&self->actor.velocity.y, -1.3f, 0.5f);
    } else {
        Math_StepToF(&self->actor.velocity.y, -0.135f, 0.05f);
    }

    if (self->unk_2B0 > 0) {
        self->unk_2B0--;
    } else {
        Math_ScaledStepToS(&self->actor.world.rot.y, self->actor.yawTowardsPlayer, 0x33E);
        self->colliderCylinder.base.ocFlags1 |= OC1_ON;
    }

    self->actor.shape.rot.y += 0x15E;
    FUN_004cfab0(&self->skelAnime);
    Math_ScaledStepToS(&self->unk_2B2, 0xFA0, 0x1F4);
    self->unk_2B4 += STEP_30FPS(self->unk_2B2);
    Math_StepToF(&self->unk_2C4, 0.075f, 0.005f);
    Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_PIHAT_SM_FLY);

    if (self->colliderTris.base.atFlags & AT_BOUNCED) {
        self->colliderTris.base.atFlags &= ~(AT_BOUNCED | AT_ON);
        self->actor.colChkInfo.health = 0;
        func_808982E0(self);
    } else if ((self->colliderCylinder.base.acFlags & AC_HIT) || (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
        func_800B3030(play, &self->actor.world.pos, &gZeroVec3f, &gZeroVec3f, 40, 7, 0, 11);
        SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 11, NA_SE_EN_EXTINCT);
        if (!(self->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
            SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 40, NA_SE_EN_PIHAT_SM_DEAD);
        }
        Actor_Kill(&self->actor);
    } else if (self->colliderTris.base.atFlags & AT_HIT) {
        self->colliderTris.base.atFlags &= ~AT_HIT;
        if (BINANG_SUB(self->actor.yawTowardsPlayer, self->actor.world.rot.y) > 0) {
            self->actor.world.rot.y -= 0x2000;
        } else {
            self->actor.world.rot.y += 0x2000;
        }
        self->unk_2B0 = 60;
    } else if (self->colliderCylinder.base.ocFlags1 & OC1_HIT) {
        self->colliderCylinder.base.ocFlags1 &= ~OC1_HIT;
        if ((BINANG_SUB(Actor_WorldYawTowardActor(&self->actor, self->colliderCylinder.base.oc),
                        self->actor.world.rot.y)) > 0) {
            self->actor.world.rot.y -= 0x1555;
        } else {
            self->actor.world.rot.y += 0x1555;
        }
        self->unk_2B0 = 15;
    }
}
}
