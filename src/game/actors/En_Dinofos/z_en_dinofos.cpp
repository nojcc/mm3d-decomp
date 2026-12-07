/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dinofos/z_en_dinofos.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d;
 * EnDinofos_IsFacingPlayer is static here because MM3D inlines it, and subtracts the sum of
 * the head and body yaw where mm subtracts each in turn (both inlined copies in the game do).
 * EnDinofos_SetupStartBreatheFire is static (MM3D inlines it); its Animation_MorphToPlayOnce is FUN_00515538. */
#include "game/actors/En_Dinofos/z_en_dinofos.h"

extern "C" {

static s32 EnDinofos_IsFacingPlayer(EnDinofos* self) {
    s16 angleToPlayer = self->actor.yawTowardsPlayer - (self->headRotY + self->actor.shape.rot.y);

    if (ABS_ALT(angleToPlayer) < 0x3000) {
        return true;
    }
    return false;
}

void EnDinofos_EnableBumperCollision(EnDinofos* self) {
    s32 i;

    if (self->isDodgingGoronPound) {
        for (i = 0; i < DINOFOS_COLLIDER_FIRE_START_INDEX; i++) {
            self->bodyAndFireCollider.elements[i].base.acDmgInfo.dmgFlags |= 0x400;
        }
        self->isDodgingGoronPound = false;
    }
}

void EnDinofos_Idle(EnDinofos* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    if (self->idleTimer != 0) {
        self->idleTimer--;
    } else if (EnDinofos_IsFacingPlayer(self)) {
        self->actionTimer = 0;
    }

    if (self->actionTimer != 0) {
        self->actionTimer--;
    } else {
        EnDinofos_ChooseAction(self, play);
    }
}

void EnDinofos_TurnToPlayer(EnDinofos* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    if (Math_ScaledStepToS(&self->actor.shape.rot.y, self->targetRotY, 0x400)) {
        EnDinofos_ChooseAction(self, play);
    }
    self->actor.world.rot.y = self->actor.shape.rot.y;
}

void EnDinofos_Recoil(EnDinofos* self, PlayState* play) {
    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        Math_StepToF(&self->actor.speed, 0.0f, 0.5f);
    }

    if (SkelAnime_Update(&self->skelAnime)) {
        EnDinofos_ChooseAction(self, play);
    }
}
void EnDinofos_JumpSlash(EnDinofos* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    self->attackTimer++;
    Math_ScaledStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0x1800);

    if ((self->actor.velocity.y < 0.0f) && (self->skelAnime.animation == EN_DINOFOS_ANIM_JUMP)) {
        self->knifeCollider.base.atFlags |= AT_ON;
        self->bodyAndFireCollider.base.acFlags |= AC_ON;
        FUN_0046bf8c(&self->skelAnime, EN_DINOFOS_ANIM_ATTACK, 1.0f, 7.0f, 13.0f, ANIMMODE_ONCE, -2.0f);
    }

    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        self->knifeCollider.base.atFlags &= ~AT_ON;
        EnDinofos_SetupLand(self);
    }
}

#ifdef NON_MATCHING
// 3 words off: in the inlined EnDinofos_IsFacingPlayer the game loads the actor field into r1 and the\nconstant into
// r2; ours swaps them.
static void EnDinofos_SetupStartBreatheFire(EnDinofos* self) {
    FUN_00515538(&self->skelAnime, EN_DINOFOS_ANIM_FIRE_START, -5.0f);
    self->bodyAndFireCollider.base.acFlags |= AC_ON;
    self->actor.speed = 0.0f;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->actionFunc = EnDinofos_StartBreatheFire;
}

void EnDinofos_Land(EnDinofos* self, PlayState* play) {
    if (SkelAnime_Update(&self->skelAnime)) {
        if ((self->isJumpingBackward == true) && (self->actor.xzDistToPlayer < 280.0f) &&
            EnDinofos_IsFacingPlayer(self) && (Rand_ZeroOne() < 0.6f)) {
            EnDinofos_SetupStartBreatheFire(self);
        } else {
            EnDinofos_ChooseAction(self, play);
        }
    }
}
#endif

static void EnDinofos_SetupEndBreatheFire(EnDinofos* self, PlayState* play) {
    FUN_0050f550(&self->skelAnime, (struct AnimationHeader*)4);
    self->bodyAndFireCollider.base.atFlags &= ~AT_ON;
    if ((play->sceneNum == SCENE_MITURIN) || (play->sceneNum == SCENE_HAKUGIN) || (play->sceneNum == SCENE_RANDOM) ||
        (play->sceneNum == SCENE_LAST_LINK)) {
        play->unk_CDEC--;
        if (play->unk_CDEC <= 0) {
            play->lightSettingOverride = 0xFF;
            play->unk_CDEC = 0;
        }
    }
    self->actionFunc = EnDinofos_EndBreatheFire;
}

void EnDinofos_BreatheFire(EnDinofos* self, PlayState* play) {
    s16 fireRotY = ((s32)Rand_CenteredFloat(0x1000) + self->actor.shape.rot.y) + self->headRotY;
    Vec3f velocity;
    Vec3f accel;
    ColliderJntSphElementDim* dim;
    s32 i;
    s32 end;
    f32 sin;
    f32 cos;
    s32 dimAlphaStep;

    SkelAnime_Update(&self->skelAnime);
    Math_ScaledStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0x800);
    sin = Math_SinS(fireRotY);
    cos = Math_CosS(fireRotY);

    dimAlphaStep = 15 - self->attackTimer;
    dimAlphaStep = CLAMP_MIN(dimAlphaStep, 0);

    velocity.x = 11.0f * sin;
    velocity.y = Rand_CenteredFloat(2.0f) + -5.4f;
    velocity.z = 11.0f * cos;
    accel.x = 0.9f * sin;
    accel.y = Rand_CenteredFloat(0.6f) + 1.4f;
    accel.z = 0.9f * cos;
    Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_DODO_J_FIRE);
    EffectSsDFire_Spawn(play, &self->jawPos, &velocity, &accel, 30, 22, 255 - (dimAlphaStep * 20), 20, 3, 8);

    end = DINOFOS_COLLIDER_FIRE_START_INDEX;
    for (i = ARRAY_COUNT(self->bodyAndFireColliderElements) - DINOFOS_COLLIDER_FIRE_START_INDEX; i > 0; i--) {
        if (self->attackTimer < (45 + -(i * 2))) {
            end = i + DINOFOS_COLLIDER_FIRE_START_INDEX;
            break;
        }
    }

    for (i = DINOFOS_COLLIDER_FIRE_START_INDEX; i < end; i++) {
        dim = &self->bodyAndFireCollider.elements[i].dim;
        fireRotY =
            (s32)(Math_CosF((self->attackTimer + ((i - 5) << 1)) * (M_PIf / 30)) * 0x2C00) + self->actor.shape.rot.y;

        dim->worldSphere.center.x = self->jawPos.x + dim->modelSphere.center.z * Math_SinS(fireRotY);
        dim->worldSphere.center.y = self->jawPos.y + dim->modelSphere.center.y;
        dim->worldSphere.center.z = self->jawPos.z + dim->modelSphere.center.z * Math_CosS(fireRotY);
    }

    if (self->attackTimer != 0) {
        self->attackTimer--;
    } else {
        EnDinofos_SetupEndBreatheFire(self, play);
    }
}
}
