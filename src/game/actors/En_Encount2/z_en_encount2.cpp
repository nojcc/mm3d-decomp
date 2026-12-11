/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Encount2/z_en_encount2.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * EnEncount2_Idle's oscillationAngle steps by 1000.0f (mm's 1500.0f, scaled by 2 / 3 for 30 frames a second), and
 * after a hit it calls FUN_00512adc with the collider's first element and whether the hit left the balloon whole
 * (arg2: false when it pops). EnEncount2_Popped spawns the explosion 40.0f above the balloon (mm 60.0f) and waits 45
 * frames (mm 30), and the inlined EnEncount2_InitEffects scales alphaFadeDelay by 3 / 2 and copies the position
 * through core registers. EnEncount2_Update (NON_MATCHING) runs the CollisionCheck_SetOC copy FUN_002130a4, and its
 * inlined EnEncount2_UpdateEffects scales the steps by 2 / 3 and fades the alpha by 7 (mm's 10).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 */
#include "game/actors/En_Encount2/z_en_encount2.h"

extern "C" {

void EnEncount2_Idle(EnEncount2* self, PlayState* play) {
    self->oscillationAngle += 1000.0f;
    self->dyna.actor.velocity.y = Math_SinS(self->oscillationAngle);
    Math_ApproachF(&self->scale, 0.1f, 0.3f, 0.01f);

    if (self->collider.base.acFlags & AC_HIT) {
        s32 arg2 = true;

        if (self->dyna.actor.colChkInfo.damageEffect == 0xE) {
            self->dyna.actor.colChkInfo.health = 0;
            self->isPopped = true;
            self->actionFunc = EnEncount2_Popped;
            arg2 = false;
        }
        FUN_00512adc(play, &self->collider.elements[0].base, arg2);
    }
}

#ifdef NON_MATCHING
// 16 words off: VFP registers in the inlined EnEncount2_InitEffects' alphaFadeDelay (the game converts fadeDelay into
// s0 and loads 0.5f into s1 before the position copy). mm stores alphaFadeDelay before alpha (29 off);
// EnEncount2_InitEffects after its caller, so armcc does not fold the constant 10 into it, as the game does not.
static void EnEncount2_InitEffects(EnEncount2* self, Vec3f* pos, s16 fadeDelay);

void EnEncount2_Popped(EnEncount2* self, PlayState* play) {
    s32 i;
    Vec3f effPos;

    Math_Vec3f_Copy(&effPos, &self->dyna.actor.world.pos);
    effPos.y += 40.0f;
    Actor_Spawn(&play->actorCtx, play, ACTOR_EN_CLEAR_TAG, effPos.x, effPos.y, effPos.z, 255, 255, 200,
                CLEAR_TAG_PARAMS(CLEAR_TAG_LARGE_EXPLOSION), 1);

    for (i = 0; i < ARRAY_COUNT(self->effects) / 2; ++i) {
        EnEncount2_InitEffects(self, &effPos, 10);
    }

    Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_MUJURA_BALLOON_BROKEN);
    self->deathTimer = 45;
    self->actionFunc = EnEncount2_Die;
}

static void EnEncount2_InitEffects(EnEncount2* self, Vec3f* pos, s16 fadeDelay) {
    s16 i;
    EnEncount2Effect* effect = self->effects;

    for (i = 0; i < ARRAY_COUNT(self->effects); i++, effect++) {
        if (!effect->isEnabled) {
            effect->isEnabled = true;
            CopyF32(&effect->pos.x, &pos->x);
            CopyF32(&effect->pos.y, &pos->y);
            CopyF32(&effect->pos.z, &pos->z);
            effect->alpha = 255;
            effect->alphaFadeDelay = fadeDelay * 3.0f / 2.0f + 0.5f;

            effect->accel.x = (Rand_ZeroOne() - 0.5f) * 10.0f;
            effect->accel.y = (Rand_ZeroOne() - 0.5f) * 10.0f;
            effect->accel.z = (Rand_ZeroOne() - 0.5f) * 10.0f;

            effect->velocity.x = Rand_ZeroOne() - 0.5f;
            effect->velocity.y = Rand_ZeroOne() - 0.5f;
            effect->velocity.z = Rand_ZeroOne() - 0.5f;

            effect->scale = (Rand_ZeroFloat(1.0f) * 0.5f) + 2.0f;
            return;
        }
    }
}
#endif

#ifdef NON_MATCHING
// EnEncount2_Update: 37 words off (compiler: struct-vfp). In the inlined EnEncount2_UpdateEffects the game loads
// pos.y and pos.z with one VLDM and pos.x on its own; armcc loads all three with one VLDM, and the registers differ.
static void EnEncount2_UpdateEffects(EnEncount2* self, PlayState* play) {
    s32 i;
    EnEncount2Effect* effect = self->effects;

    for (i = 0; i < ARRAY_COUNT(self->effects); i++, effect++) {
        if (effect->isEnabled) {
            effect->pos.x += effect->velocity.x * (2.0f / 3);
            effect->pos.y += effect->velocity.y * (2.0f / 3);
            effect->pos.z += effect->velocity.z * (2.0f / 3);
            effect->velocity.x += effect->accel.x * (2.0f / 3);
            effect->velocity.y += effect->accel.y * (2.0f / 3);
            effect->velocity.z += effect->accel.z * (2.0f / 3);

            if (effect->alphaFadeDelay != 0) {
                effect->alphaFadeDelay--;
            } else {
                effect->alpha -= 7;
                if (effect->alpha < 7) {
                    effect->isEnabled = 0;
                }
            }
        }
    }
}

void EnEncount2_Update(Actor* thisx, PlayState* play) {
    EnEncount2* self = (EnEncount2*)thisx;
    s32 pad;

    DECR(self->deathTimer);

    self->dyna.actor.shape.rot.y = self->dyna.actor.world.rot.y;
    Actor_SetFocus(&self->dyna.actor, 30.0f);
    Actor_SetScale(&self->dyna.actor, self->scale);
    self->actionFunc(self, play);
    Actor_MoveWithGravity(&self->dyna.actor);
    EnEncount2_UpdateEffects(self, play);

    if (!self->isPopped) {
        Collider_UpdateSpheresElement(&self->collider, 0, &self->dyna.actor);
        CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
        FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    }
}
#endif
}
