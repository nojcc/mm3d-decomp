/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Fz/z_en_fz.c.
 * Function body unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the third argument MM3D's
 * CollisionCheck_SpawnShieldParticles takes. EnFz_Appear raises envAlpha by 5 where mm's raises it by 8, and
 * EnFz_SetupIdleStationary and EnFz_SetupAimForSkate, static here because MM3D inlines them, set mainTimer to 60
 * where mm's set 40. EnFz_Disappear lowers envAlpha by 11 (mm's 16, scaled for 30 frames a second) and
 * EnFz_SetupDie sets mainTimer to 90 (mm's 60). EnFz_SetupAppear, static because EnFz_Wait inlines it, sets mainTimer
 * to 30 (mm's 20). */
#include "game/actors/En_Fz/z_en_fz.h"

extern "C" {

void EnFz_Damaged(EnFz* self, PlayState* play, Vec3f* hitPos, s32 numEffects, f32 randPosRange) {
    s32 i;
    Vec3f pos;
    Vec3f velocity;
    Vec3f accel;
    Color_RGBA8 primColor;
    Color_RGBA8 envColor;
    f32 scale;
    s32 life;

    accel.x = accel.z = 0.0f;
    accel.y = -1.0f;
    primColor.r = 155;
    primColor.g = 255;
    primColor.b = 255;
    primColor.a = 255;
    envColor.r = 200;
    envColor.g = 200;
    envColor.b = 200;

    for (i = 0; i < numEffects; i++) {
        scale = 0.6f + Rand_CenteredFloat(0.3f);
        life = 12 + (s32)Rand_CenteredFloat(5.0f);
        pos.x = hitPos->x + Rand_CenteredFloat(randPosRange);
        pos.y = hitPos->y + Rand_ZeroFloat(randPosRange);
        pos.z = hitPos->z + Rand_CenteredFloat(randPosRange);
        velocity.x = Rand_CenteredFloat(10.0f);
        velocity.y = Rand_ZeroFloat(10.0f) + 2.0f;
        velocity.z = Rand_CenteredFloat(10.0f);
        EffectSsEnIce_Spawn(play, &pos, scale, &velocity, &accel, &primColor, &envColor, life);
    }

    CollisionCheck_SpawnShieldParticles(play, hitPos, 8);
}

static void EnFz_SetupIdleStationary(EnFz* self) {
    self->state = FZ_STATE_FULLSIZE;
    self->mainTimer = 60;
    self->isBgEnabled = true;
    self->isColliderActive = true;
    self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
    self->actor.gravity = -1.0f;
    self->actionFunc = EnFz_IdleStationary;
}

static void EnFz_SetupAimForSkate(EnFz* self) {
    self->state = FZ_STATE_FULLSIZE;
    self->mainTimer = 60;
    self->isBgEnabled = true;
    self->isColliderActive = true;
    self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
    self->actor.gravity = -1.0f;
    self->actionFunc = EnFz_AimForSkate;
}

void EnFz_Appear(EnFz* self, PlayState* play) {
    if (self->mainTimer == 0) {
        self->envAlpha += 5;
        if (self->envAlpha > 255) {
            self->envAlpha = 255;
        }

        if (Math_SmoothStepToF(&self->actor.scale.y, 0.008f, 1.0f, 0.0005f, 0.0f) == 0.0f) {
            if (ENFZ_GET_APPEAR_TYPE(&self->actor)) {
                EnFz_SetupIdleStationary(self);
            } else {
                EnFz_SetupAimForSkate(self);
            }
        }
    }
}

static void EnFz_SetupAppear(EnFz* self) {
    self->state = FZ_STATE_CHANGING;
    self->mainTimer = 30;
    self->unkBD2 = 4000;
    self->actionFunc = EnFz_Appear;
}

void EnFz_Wait(EnFz* self, PlayState* play) {
    if ((self->mainTimer == 0) && (self->actor.xzDistToPlayer < 400.0f)) {
        EnFz_SetupAppear(self);
    }
}

void EnFz_Disappear(EnFz* self, PlayState* play) {
    self->envAlpha -= 11;
    if (self->envAlpha > 255) {
        self->envAlpha = 0;
    }

    if (Math_SmoothStepToF(&self->actor.scale.y, 0, 1.0f, 0.0005f, 0.0f) == 0.0f) {
        EnFz_SetupWait(self);
    }
}

void EnFz_SetupDie(EnFz* self, PlayState* play) {
    self->state = FZ_STATE_HIDDEN;
    self->speedXZ = 0.0f;
    self->actor.gravity = 0.0f;
    self->actor.velocity.y = 0.0f;
    self->actor.speed = 0.0f;
    self->isBgEnabled = true;
    self->isColliderActive = false;
    self->isDying = true;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    self->drawBody = false;
    self->mainTimer = 90;
    Actor_ChangeCategory(play, &play->actorCtx, &self->actor, ACTORCAT_PROP);
    Item_DropCollectibleRandom(play, &self->actor, &self->actor.world.pos, (0xA << 4)); // drop table 0xA
    self->actionFunc = EnFz_Die;
}

void EnFz_Die(EnFz* self, PlayState* play) {
    if (self->mainTimer == 0) {
        Actor_Kill(&self->actor);
    }
}
}
