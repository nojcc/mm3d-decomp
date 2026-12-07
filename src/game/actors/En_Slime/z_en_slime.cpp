/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Slime/z_en_slime.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: the colour filter is
 * opaque red at 160 for 21 frames (mm's 255, translucent, 20), the timer is 30 (mm's 20) and set after the speed.
 * EnSlime_IceBlockThaw's colour filter runs 15 frames (mm's 10), and its EnSlime_SetupIdle (static: MM3D inlines
 * it) sets the speed, then a timer of 40 (mm's 25), then the action. EnSlime_Idle wobbles in steps of 2pi/8 (mm's
 * 2pi/5) and squashes below a timer of 38 (mm's 24), with each scale term written (0.13f * timerFactor) * sin where
 * mm writes sin * (...); its EnSlime_SetupTurnToPlayer sets the speed first and a timer of 12 (mm's 8), and its
 * EnSlime_SetupMoveInDirection a timer of 180 (mm's 120). EnSlime_Blink and both setups are static: MM3D inlines them.
 * sBubblePrimColor and sBubbleEnvColor are placed at their addresses (symbols/data.csv); mm's sBubbleAccel is
 * sEnSlimeBubbleAccel, in another data area. */
#include "game/actors/En_Slime/z_en_slime.h"

extern "C" {

static Color_RGBA8 sBubblePrimColor = { 255, 255, 255, 255 };
static Color_RGBA8 sBubbleEnvColor = { 150, 150, 150, 0 };

void EnSlime_SetupDamaged(EnSlime* self, PlayState* play, s32 arg2) {
    s32 i;
    Vec3f effectVelocity;
    Vec3f effectPos;
    f32 ySin;
    f32 yCos;

    self->collider.base.acFlags &= ~AC_ON;
    if (self->actor.velocity.y > 0.0f) {
        self->actor.velocity.y = 0.0f;
    }
    Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_RED, 160, COLORFILTER_BUFFLAG_OPA, 21);
    self->actor.speed = 10.0f;
    self->timer = 30;
    if (arg2 == true) {
        func_800BE504(&self->actor, &self->collider);
    }

    self->eyeTexIndex = EN_SLIME_EYETEX_OPEN;
    Actor_SetScale(&self->actor, 0.01f);
    self->wobbleRot.x = Rand_ZeroOne() * (M_PIf * 2);
    self->wobbleRot.z = Rand_ZeroOne() * (M_PIf * 2);
    ySin = Math_SinS(self->actor.world.rot.y) * 10.0f;
    yCos = Math_CosS(self->actor.world.rot.y) * 10.0f;
    effectPos.x = self->actor.world.pos.x + ySin;
    effectPos.y = self->actor.world.pos.y + 20.0f;
    effectPos.z = self->actor.world.pos.z + yCos;
    EffectSsGSplash_Spawn(play, &effectPos, NULL, NULL, 1, 550);

    for (i = 0; i < 10; i++) {
        effectPos.x = Rand_CenteredFloat(40.0f) + self->actor.world.pos.x + ySin;
        effectPos.y = Rand_CenteredFloat(10.0f) + self->actor.world.pos.y + 40.0f;
        effectPos.z = Rand_CenteredFloat(40.0f) + self->actor.world.pos.z + yCos;

        effectVelocity.x = ((Rand_ZeroOne() * 3.5f) + 1.0f) * -Math_SinS(self->actor.world.rot.y);
        effectVelocity.z = ((Rand_ZeroOne() * 3.5f) + 1.0f) * -Math_CosS(self->actor.world.rot.y);

        effectVelocity.y = (Rand_ZeroOne() * 6.0f) + 2.0f;
        EffectSsDtBubble_SpawnCustomColor(play, &effectPos, &effectVelocity, &sEnSlimeBubbleAccel, &sBubblePrimColor,
                                          &sBubbleEnvColor, Rand_S16Offset(40, 20), 20, 0);
    }

    if (self->actor.colChkInfo.health == 0) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_SLIME_DEAD);
    } else {
        Actor_PlaySfx(&self->actor, NA_SE_EN_SLIME_DAMAGE);
    }
    self->actionFunc = EnSlime_Damaged;
}

static void EnSlime_SetupIdle(EnSlime* self) {
    self->actor.speed = 0.0f;
    self->timer = 40;
    self->actionFunc = EnSlime_Idle;
}

void EnSlime_IceBlockThaw(EnSlime* self, PlayState* play) {
    s32 iceBlockTimerAdj;

    self->actor.colorFilterTimer = 15;
    if ((self->actor.child != NULL) && (self->actor.child->update != NULL)) {
        iceBlockTimerAdj = (0.1f - self->actor.child->scale.y) * 10.0f * 255.0f;
        self->iceBlockTimer = CLAMP(iceBlockTimerAdj, 0, ICE_BLOCK_UNUSED);
    } else {
        self->actor.child = NULL;
        iceBlockTimerAdj = self->iceBlockTimer + 10;
        self->iceBlockTimer = CLAMP_MAX(iceBlockTimerAdj, ICE_BLOCK_UNUSED);
    }

    if (self->iceBlockTimer == ICE_BLOCK_UNUSED) {
        self->collider.base.acFlags |= AC_ON;
        self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
        self->actor.flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED;
        EnSlime_SetupIdle(self);
    }
}

static void EnSlime_Blink(EnSlime* self) {
    if (self->eyeTexIndex != EN_SLIME_EYETEX_OPEN) {
        self->eyeTexIndex++;
        if (self->eyeTexIndex == EN_SLIME_EYETEX_MAX) {
            self->eyeTexIndex = EN_SLIME_EYETEX_OPEN;
        }
    } else if (Rand_ZeroOne() < 0.05f) {
        self->eyeTexIndex = EN_SLIME_EYETEX_HALF;
    }
}

static void EnSlime_SetupTurnToPlayer(EnSlime* self) {
    self->actor.speed = 0.0f;
    self->actor.shape.rot.x = 0;
    self->actor.shape.rot.z = 0;
    self->timer = 12;
    self->actionFunc = EnSlime_TurnToPlayer;
}

static void EnSlime_SetupMoveInDirection(EnSlime* self) {
    self->timer = 180;

    if (FUN_00503b04(&self->actor, &self->actor.home.pos) > 120.0f) {
        self->idleRotY = FUN_004e81c4(&self->actor, &self->actor.home.pos);
    } else if (Rand_ZeroOne() < 0.7f) {
        self->idleRotY = (s32)Rand_CenteredFloat(0x4000) + self->actor.shape.rot.y;
    }
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->actionFunc = EnSlime_MoveInDirection;
}

void EnSlime_Idle(EnSlime* self, PlayState* play) {
    f32 timerFactor;
    f32 scale;

    self->timer--;
    timerFactor = sqrtf(self->timer) * 0.2f;
    EnSlime_Blink(self);

    scale = (((0.13f * timerFactor) * Math_SinF(self->timer * (2 * M_PIf / 8))) + 1.0f) * 0.01f;
    self->actor.scale.x = scale;
    self->actor.scale.z = scale;
    if (self->timer < 38) {
        self->actor.scale.y = (((0.05f * timerFactor) * Math_CosF(self->timer * (2 * M_PIf / 8))) + 1.0f) * 0.01f;
    }

    self->actor.shape.rot.x = Rand_CenteredFloat(0x200) * timerFactor;
    self->actor.shape.rot.z = Rand_CenteredFloat(0x200) * timerFactor;

    if ((Player_GetMask(play) != PLAYER_MASK_STONE) && (self->actor.xzDistToPlayer < 280.0f) &&
        Actor_IsFacingPlayer(&self->actor, 0x5000)) {
        EnSlime_SetupTurnToPlayer(self);
    } else if (self->timer == 0) {
        EnSlime_SetupMoveInDirection(self);
    }
}
}
