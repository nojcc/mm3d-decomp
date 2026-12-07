/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Karebaba/z_en_karebaba.c.
 * `this` is `self` in C++ as in zeldaret/oot3d. EnKarebaba_ResetColliders and EnKarebaba_SetupDead are static: MM3D
 * inlines them into EnKarebaba_DeadItemDrop. EnKarebaba_SetupDead's 300 is mm's 200 scaled for 30 frames a second, and
 * EnKarebaba_Regrow grows over 30 frames, mm's 20. */
#include "game/actors/En_Karebaba/z_en_karebaba.h"

extern "C" {

static void EnKarebaba_ResetColliders(EnKarebaba* self) {
    self->hurtCollider.dim.radius = 7;
    self->hurtCollider.dim.height = 25;
    self->hurtCollider.base.colMaterial = COL_MATERIAL_HARD;
    self->hurtCollider.base.acFlags |= AC_HARD;
    self->attackCollider.dim.height = 25;
}

static void EnKarebaba_SetupDead(EnKarebaba* self) {
    FUN_0048e844(&self->skelAnime, &gDekuBabaFastChompAnim, 0.0f, 0.0f, 0.0f, ANIMMODE_ONCE, 0.0f);
    EnKarebaba_ResetColliders(self);
    self->actor.shape.rot.x = -0x4000;
    self->timer = 300;
    self->actor.parent = NULL;
    self->actor.shape.shadowScale = 0.0f;
    self->drawDmgEffAlpha = 0.0f;
    Math_Vec3f_Copy(&self->actor.world.pos, &self->actor.home.pos);
    self->actionFunc = EnKarebaba_Dead;
}

void EnKarebaba_DeadItemDrop(EnKarebaba* self, PlayState* play) {
    if (self->timer != 0) {
        self->timer--;
    }

    if (Actor_HasParent(&self->actor, play) || (self->timer == 0)) {
        EnKarebaba_SetupDead(self);
    } else {
        Actor_OfferGetItemNearby(&self->actor, play, GI_DEKU_STICKS_1);
    }
}
void EnKarebaba_Regrow(EnKarebaba* self, PlayState* play) {
    f32 scale;

    self->timer++;
    scale = self->timer * (1.0f / 30.0f);
    Actor_SetScale(&self->actor, 0.005f * scale);
    self->actor.world.pos.y = self->actor.home.pos.y + (14.0f * scale);

    if (self->timer == 30) {
        self->actor.flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED;
        self->actor.flags |= (ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE);
        if (self->actor.params == ENKAREBABA_1) {
            Actor_ChangeCategory(play, &play->actorCtx, &self->actor, ACTORCAT_ENEMY);
        }
        EnKarebaba_SetupIdle(self);
    }
}
#ifdef NON_MATCHING
// The scratch registers for the dust loop's counts and the float zero differ.
static void EnKarebaba_SpawnIceEffects(EnKarebaba* self, PlayState* play) {
    s32 bodyPartsCount;

    if (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX) {
        self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FIRE;
        self->drawDmgEffAlpha = 0.0f;

        if (self->actor.params == KAREBABA_MINI) {
            bodyPartsCount = 1;
        } else {
            bodyPartsCount = KAREBABA_BODYPART_MAX;
        }
        Actor_SpawnIceEffects(play, &self->actor, self->bodyPartsPos, bodyPartsCount, 4, 0.3f, 0.2f);
    }
}

static void EnKarebaba_SetupDeadItemDrop(EnKarebaba* self, PlayState* play) {
    Actor_SetScale(&self->actor, 0.03f);
    self->actor.shape.yOffset = 1000.0f;
    self->actor.shape.shadowScale = 3.0f;
    self->actor.shape.rot.x -= 0x4000;
    self->actor.gravity = 0.0f;
    self->actor.velocity.y = 0.0f;
    Actor_ChangeCategory(play, &play->actorCtx, &self->actor, ACTORCAT_MISC);
    self->timer = 300;
    self->actor.flags &= ~ACTOR_FLAG_DRAW_CULLING_DISABLED;
    self->drawDmgEffAlpha = 0.0f;
    self->actionFunc = EnKarebaba_DeadItemDrop;
}

void EnKarebaba_Dying(EnKarebaba* self, PlayState* play) {
    s32 i;
    Vec3f dustPos;
    f32 xIncr;
    f32 yIncr;
    f32 zIncr;

    if (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX) {
        self->timer--;
        if (self->timer == 0) {
            self->actor.gravity = -0.8f;
            self->actor.speed = 3.0f;
            self->actor.velocity.y = 4.0f;
            self->actor.world.rot.y = self->actor.shape.rot.y + 0x8000;
            EnKarebaba_SpawnIceEffects(self, play);
        }
    } else {
        Math_StepToF(&self->actor.speed, 0.0f, 0.1f);

        if (self->timer == 0) {
            Math_ScaledStepToS(&self->actor.shape.rot.x, 0x4800, 0x71C);
            EffectSsHahen_SpawnBurst(play, &self->actor.world.pos, 3.0f, 0, 12, 5, 1, HAHEN_OBJECT_DEFAULT, 10, -1);

            if ((self->actor.scale.x > 0.005f) && ((self->actor.bgCheckFlags & BGCHECKFLAG_GROUND_TOUCH) ||
                                                   (self->actor.bgCheckFlags & BGCHECKFLAG_WALL))) {
                self->actor.scale.z = 0.0f;
                self->actor.scale.y = 0.0f;
                self->actor.scale.x = 0.0f;
                self->actor.speed = 0.0f;
                self->actor.flags &= ~(ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE);
                EffectSsHahen_SpawnBurst(play, &self->actor.world.pos, 3.0f, 0, 12, 5, 15, HAHEN_OBJECT_DEFAULT, 10,
                                         -1);
            }

            if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND_TOUCH) {
                Actor_PlaySfx(&self->actor, NA_SE_EN_EYEGOLE_ATTACK);
                self->timer = 1;
            }
        } else if (self->timer == 1) {
            Math_Vec3f_Copy(&dustPos, &self->actor.world.pos);

            yIncr = Math_SinS(self->actor.shape.rot.x) * 20.0f;
            xIncr = -20.0f * Math_CosS(self->actor.shape.rot.x) * Math_SinS(self->actor.shape.rot.y);
            zIncr = -20.0f * Math_CosS(self->actor.shape.rot.x) * Math_CosS(self->actor.shape.rot.y);

            for (i = 0; i < 4; i++) {
                func_800B1210(play, &dustPos, &gZeroVec3f, &gZeroVec3f, 500, 50);
                dustPos.x += xIncr;
                dustPos.y += yIncr;
                dustPos.z += zIncr;
            }

            func_800B1210(play, &self->actor.home.pos, &gZeroVec3f, &gZeroVec3f, 500, 100);
            EnKarebaba_SetupDeadItemDrop(self, play);
        }
    }
}
#endif
}
