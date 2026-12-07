/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dekubaba/z_en_dekubaba.c.
 * `this` is `self` in C++ as in zeldaret/oot3d. MM3D's timer counts 30 frames a second, so the head's arc reads it
 * scaled by 2/3 and rounded to mm's count; EnDekubaba_SetupHit's stun lasts 63 frames, mm's 42, and its other color
 * filter and its spark alpha (3.0f, mm's 2.0f) are MM3D's own. */
#include "game/actors/En_Dekubaba/z_en_dekubaba.h"

extern "C" {

#ifdef NON_MATCHING
// 133 words off, 3 instructions short: MM3D computes &stemSectionAngle[0] once into r3 ahead of the branches and copies
// it to r0 for each call, which takes fp and shifts the registers of every branch after it.
void EnDekubaba_Retract(EnDekubaba* self, PlayState* play) {
    f32 headDistHorizontal;
    f32 headDistVertical;
    f32 xShift;
    f32 zShift;
    f32 frames;

    if (self->timer != 0) {
        self->timer--;
    }

    FUN_004cfab0(&self->skelAnime);

    self->actor.scale.x = self->actor.scale.y = self->actor.scale.z =
        self->size * ((0.5f + self->timer * (1.0f / 30)) * 0.01f);
    Math_ScaledStepToS(&self->actor.shape.rot.x, -0x4000, 0x300);

    frames = (s32)((self->timer > 0) ? (self->timer * 2.0f / 3.0f + 0.5f) : (self->timer * 2.0f / 3.0f - 0.5f));
    headDistVertical = (Math_SinF(CLAMP_MAX(frames * 0.033f, 0.7f) * M_PIf) * 32.0f) + 14.0f;

    if (self->actor.shape.rot.x < -0x38E3) {
        headDistHorizontal = 0.0f;
    } else if (self->actor.shape.rot.x < -0x238E) {
        Math_ScaledStepToS(&self->stemSectionAngle[0], -0x4000, 0x555);
        headDistHorizontal = Math_CosS(self->stemSectionAngle[0]) * 20.0f;
    } else if (self->actor.shape.rot.x < -0xE38) {
        Math_ScaledStepToS(&self->stemSectionAngle[0], -0x5555, 0x555);
        Math_ScaledStepToS(&self->stemSectionAngle[1], -0x4000, 0x555);
        Math_ScaledStepToS(&self->stemSectionAngle[2], -0x4000, 0x333);

        headDistHorizontal = 20.0f * (Math_CosS(self->stemSectionAngle[0]) + Math_CosS(self->stemSectionAngle[1])) +
                             (headDistVertical -
                              20.0f * (-Math_SinS(self->stemSectionAngle[0]) - Math_SinS(self->stemSectionAngle[1]))) *
                                 Math_CosS(self->stemSectionAngle[2]) / -Math_SinS(self->stemSectionAngle[2]);
    } else {
        Math_ScaledStepToS(&self->stemSectionAngle[0], -0x5555, 0x555);
        Math_ScaledStepToS(&self->stemSectionAngle[1], -0x5555, 0x333);
        Math_ScaledStepToS(&self->stemSectionAngle[2], -0x4000, 0x333);

        headDistHorizontal = 20.0f * (Math_CosS(self->stemSectionAngle[0]) + Math_CosS(self->stemSectionAngle[1])) +
                             (headDistVertical -
                              20.0f * (-Math_SinS(self->stemSectionAngle[0]) - Math_SinS(self->stemSectionAngle[1]))) *
                                 Math_CosS(self->stemSectionAngle[2]) / -Math_SinS(self->stemSectionAngle[2]);
    }

    self->actor.world.pos.y = self->actor.home.pos.y + (headDistVertical * self->size);
    xShift = headDistHorizontal * self->size * Math_SinS(self->actor.shape.rot.y);
    zShift = headDistHorizontal * self->size * Math_CosS(self->actor.shape.rot.y);
    self->actor.world.pos.x = self->actor.home.pos.x + xShift;
    self->actor.world.pos.z = self->actor.home.pos.z + zShift;

    EffectSsHahen_SpawnBurst(play, &self->actor.home.pos, self->size * 3.0f, 0, self->size * 12.0f, self->size * 5.0f,
                             1, HAHEN_OBJECT_DEFAULT, 10, -1);
    if (self->timer == 0) {
        EnDekubaba_SetupWait(self);
    }
}
#endif

static void EnDekubaba_SetupLunge(EnDekubaba* self) {
    Animation_PlayOnce(&self->skelAnime, &gDekuBabaPauseChompAnim);
    self->timer = 0;
    self->actionFunc = EnDekubaba_Lunge;
}

void EnDekubaba_PrepareLunge(EnDekubaba* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (self->timer != 0) {
        self->timer--;
    }

    Math_SmoothStepToS(&self->actor.shape.rot.x, 0x1800, 2, 0xE38, 0x71C);
    Math_ApproachS(&self->actor.shape.rot.y, Math_Vec3f_Yaw(&self->actor.home.pos, &player->actor.world.pos), 2, 0xE38);
    Math_ScaledStepToS(self->stemSectionAngle, 0xAAA, 0x444);
    Math_ScaledStepToS(&self->stemSectionAngle[1], -0x4718, 0x888);
    Math_ScaledStepToS(&self->stemSectionAngle[2], -0x6AA4, 0x888);

    if (self->timer == 0) {
        EnDekubaba_SetupLunge(self);
    }

    EnDekubaba_UpdateHeadPosition(self);
}

void EnDekubaba_SetupHit(EnDekubaba* self, s32 hitType) {
    Animation_MorphToPlayOnce(&self->skelAnime, &gDekuBabaPauseChompAnim, -5.0f);
    self->timer = hitType;
    self->collider.base.acFlags &= ~AC_ON;
    Actor_SetScale(&self->actor, self->size * 0.01f);

    if (hitType == DEKUBABA_HIT_STUN_NUT) {
        Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_BLUE, 155, COLORFILTER_BUFFLAG_OPA, 63);
    } else if (hitType == DEKUBABA_HIT_STUN_ELECTRIC) {
        Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_BLUE, 155, COLORFILTER_BUFFLAG_OPA, 63);
        self->drawDmgEffType = ACTOR_DRAW_DMGEFF_ELECTRIC_SPARKS_LARGE;
        self->drawDmgEffScale = 0.75f;
        self->drawDmgEffAlpha = 3.0f;
    } else {
        Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_RED, 160, COLORFILTER_BUFFLAG_OPA, 21);
    }
    self->actionFunc = EnDekubaba_Hit;
}
}
