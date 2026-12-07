/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Honotrap/z_en_honotrap.c. Function body as mm's but for `this`, which is `self` in C++ as
 * in zeldaret/oot3d, and MM3D's timer of 120 where mm's is 80. EnHonotrap_EyeOpen and EnHonotrap_EyeOpen2 also set
 * the actor's colorFilterTimer to 60 each frame, which mm's do not. */
#include "game/actors/En_Honotrap/z_en_honotrap.h"

extern "C" {

void EnHonotrap_SetupEyeIdle2(EnHonotrap* self) {
    self->eyeState = HONOTRAP_EYE_SHUT;
    self->timer = 120;
    self->unk2D8 = 0;
    self->actionFunc = EnHonotrap_EyeIdle2;
}
#ifdef NON_MATCHING
// EnHonotrap_EyeIdle is 3 words off: MM3D loads yawTowardsPlayer into r2 and shape.rot.y into r1 for the angle, where
// this loads them the other way round. Its timers are 1.5 times mm's: 300, 45 and a 60-frame red filter.
static void EnHonotrap_SetupEyeOpen(EnHonotrap* self) {
    self->actionFunc = EnHonotrap_EyeOpen;
    Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_RED, 255, COLORFILTER_BUFFLAG_OPA, 60);
    self->timer = 45;
    Actor_PlaySfx(&self->actor, NA_SE_EV_RED_EYE);
}

void EnHonotrap_EyeIdle(EnHonotrap* self, PlayState* play) {
    if (self->actor.child != NULL) {
        self->timer = 300;
    } else if ((self->timer <= 0) && (self->actor.xzDistToPlayer < 750.0f)) {
        if ((self->actor.playerHeightRel < 0.0f) && (self->actor.playerHeightRel > -700.0f)) {
            s16 angle = self->actor.yawTowardsPlayer - self->actor.shape.rot.y;

            if ((angle > -0x4000) && (angle < 0x4000)) {
                EnHonotrap_SetupEyeOpen(self);
            }
        }
    }
}
#endif
static void EnHonotrap_SetupEyeAttack(EnHonotrap* self) {
    self->actionFunc = EnHonotrap_EyeAttack;
    self->eyeState = HONOTRAP_EYE_OPEN;
}

void EnHonotrap_EyeOpen(EnHonotrap* self, PlayState* play) {
    self->eyeState--;
    self->actor.colorFilterTimer = 60;
    if (self->eyeState <= HONOTRAP_EYE_OPEN) {
        EnHonotrap_SetupEyeAttack(self);
        Actor_SpawnAsChild(
            &play->actorCtx, &self->actor, play, ACTOR_EN_HONOTRAP,
            (Math_SinS(self->actor.shape.rot.y) * 12.0f) + self->actor.home.pos.x, self->actor.home.pos.y - 10.0f,
            (Math_CosS(self->actor.shape.rot.y) * 12.0f) + self->actor.home.pos.z, self->actor.home.rot.x,
            self->actor.home.rot.y, self->actor.home.rot.z, HONOTRAP_TYPE_FLAME_MOVE);
    }
}
#ifdef NON_MATCHING
// EnHonotrap_EyeIdle2 is 3 words off as EnHonotrap_EyeIdle is: yawTowardsPlayer and shape.rot.y load into r2 and r1 in
// the game. Its red filter and timer last 60 frames (40 in mm).
static void EnHonotrap_SetupEyeOpen2(EnHonotrap* self) {
    Actor_PlaySfx(&self->actor, NA_SE_EV_RED_EYE);
    Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_RED, 255, COLORFILTER_BUFFLAG_OPA, 60);
    self->timer = 60;
    self->actionFunc = EnHonotrap_EyeOpen2;
}

void EnHonotrap_EyeIdle2(EnHonotrap* self, PlayState* play) {
    if ((self->timer <= 0) && (self->actor.xzDistToPlayer < 120.0f)) {
        if ((self->actor.playerHeightRel < 0.0f) && (self->actor.playerHeightRel > -700.0f)) {
            s16 angle = self->actor.yawTowardsPlayer - self->actor.shape.rot.y;

            if ((angle > -0x4000) && (angle < 0x4000)) {
                EnHonotrap_SetupEyeOpen2(self);
            }
        }
    }
}
#endif

static void EnHonotrap_SetupEyeAttack2(EnHonotrap* self);

void EnHonotrap_EyeOpen2(EnHonotrap* self, PlayState* play) {
    s32 pad;

    self->eyeState--;
    self->actor.colorFilterTimer = 60;
    if (self->eyeState <= HONOTRAP_EYE_OPEN) {
        Actor_SpawnAsChild(
            &play->actorCtx, &self->actor, play, ACTOR_EN_HONOTRAP,
            (Math_SinS(self->actor.shape.rot.y) * 12.0f) + self->actor.home.pos.x, self->actor.home.pos.y,
            (Math_CosS(self->actor.shape.rot.y) * 12.0f) + self->actor.home.pos.z, self->actor.home.rot.x,
            self->actor.home.rot.y, self->actor.home.rot.z, HONOTRAP_TYPE_FLAME_GROUP);
        EnHonotrap_SetupEyeAttack2(self);
    }
}

static void EnHonotrap_SetupEyeAttack2(EnHonotrap* self) {
    self->actionFunc = EnHonotrap_EyeAttack2;
    self->eyeState = HONOTRAP_EYE_OPEN;
}
}
