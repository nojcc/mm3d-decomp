/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Slime/z_en_slime.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: the colour filter is
 * opaque red at 160 for 21 frames (mm's 255, translucent, 20), the timer is 30 (mm's 20) and set after the speed.
 * EnSlime_IceBlock holds the colour filter for 15 frames (mm's 10) and steps the ice timer down by 5.
 * Its thaw setup is inlined: gravity -2, an opaque grey filter for 15 frames (mm's translucent, 10).
 * EnSlime_IceBlockThaw's colour filter runs 15 frames (mm's 10), and its EnSlime_SetupIdle (MM3D inlines it
 * here) sets the speed, then a timer of 40 (mm's 25), then the action. EnSlime_Idle wobbles in steps of 2pi/8 (mm's
 * 2pi/5) and squashes below a timer of 38 (mm's 24), with each scale term written (0.13f * timerFactor) * sin where
 * mm writes sin * (...); its EnSlime_SetupTurnToPlayer sets the speed first and a timer of 12 (mm's 8), and its
 * EnSlime_SetupMoveInDirection a timer of 180 (mm's 120). EnSlime_Blink and EnSlime_SetupMoveInDirection are static:
 * MM3D inlines them. EnSlime_SetupIdle and EnSlime_SetupTurnToPlayer are inlined here too, but MM3D also has them out
 * of line (0x30B950, 0x443D44), called from EnSlime_MoveToHome and EnSlime_Land (z_en_slime_2.cpp).
 * EnSlime_Thaw is static: MM3D inlines it into EnSlime_Stun, which also inlines EnSlime_SetupMoveInDirection.
 * sBubblePrimColor and sBubbleEnvColor are placed at their addresses (symbols/data.csv); mm's sBubbleAccel is
 * sEnSlimeBubbleAccel, in another data area.
 * EnSlime_TurnToPlayer: factorY is an s32 (mm's f32), converted at each use; the scale grows to the timer's 12 (mm's
 * 8). Its EnSlime_SetupJump (static: MM3D inlines it) sets a timer of 18 (mm's 12) and copies scale.x to scale.z
 * through a core register.
 * EnSlime_Jump copies scale.x to scale.z through a core register; its EnSlime_SetupLand (static: MM3D inlines it)
 * sets a timer of 24 (mm's 15).
 * EnSlime_ReactToBluntHit wobbles in steps of 2pi/8 (mm's 2pi/5), sets the XZ scale while the timer is at most 46
 * (mm's below 30), turns AC_ON back on at 24 (mm's 15), and writes each scale term (0.08f * timerFactor) * cos where
 * mm writes cos * (...); its EnSlime_SetupMoveToHome (static: MM3D inlines it) sets a timer of 36 (mm's 24).
 * EnSlime_Damaged wobbles every 8 frames (mm's 5), tested as !(timer % 8); EnSlime_SetupDead is static (MM3D
 * inlines it there).
 * EnSlime_Dead (under NON_MATCHING) computes each bubble speed before its sign and multiplies it by the sign
 * (mm: sign * (...)); its EnSlime_SetupWaitForRevive (static: MM3D inlines it) passes MM3D's unk_2D4 to FUN_005dfd80
 * when it is set. EnSlime_WaitForRevive inlines EnSlime_SetupRevive and, when unk_2D4 is set, passes it to
 * FUN_005dfc9c. sColChkInfoInit is { 1, 22, 35, 60 }, placed after the bubble colours.
 * EnSlime_SpawnIceBlock's color filter is 15 frames (mm's 10, 0x2FDD10), and a failed spawn stores the gravity before
 * the attention flag (0x2FDDA0, 0x2FDDA4); EnSlime_SetupIceBlock is static (MM3D inlines it). wobbleRot is mm's
 * iceBlockSnapPos too: the two share one Vec3f.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 */
#include "game/actors/En_Slime/z_en_slime.h"

extern "C" {

static Color_RGBA8 sBubblePrimColor = { 255, 255, 255, 255 };
static Color_RGBA8 sBubbleEnvColor = { 150, 150, 150, 0 };
static CollisionCheckInfoInit sColChkInfoInit = { 1, 22, 35, 60 };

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

void EnSlime_SetupIdle(EnSlime* self) {
    self->actor.speed = 0.0f;
    self->timer = 40;
    self->actionFunc = EnSlime_Idle;
}

#ifdef NON_MATCHING
// 27 off, one long. The ice timer's clamp is two predicated stores in the game; armcc picks the value and stores
// it once. The filter is 15 frames (mm's 10) and the thaw setup is inlined.
void EnSlime_IceBlockThaw(EnSlime* self, PlayState* play);

static void EnSlime_SetupIceBlockThaw(EnSlime* self) {
    self->actor.colorFilterTimer = 0;
    self->actor.gravity = -2.0f;
    Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_GRAY, COLORFILTER_INTENSITY_FLAG | 255,
                         COLORFILTER_BUFFLAG_OPA, 15);
    self->actionFunc = EnSlime_IceBlockThaw;
}

void EnSlime_IceBlock(EnSlime* self, PlayState* play) {
    if (self->iceBlockTimer == 0) {
        if ((self->actor.child == NULL) || (self->actor.child->update == NULL) ||
            !(self->actor.child->scale.y >= 0.1f)) {
            EnSlime_SetupIceBlockThaw(self);
        }
    } else {
        self->actor.colorFilterTimer = 15;
        self->iceBlockTimer = CLAMP_MIN(self->iceBlockTimer - 5, 0);
    }
}
#endif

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

void EnSlime_SetupTurnToPlayer(EnSlime* self) {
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

static void EnSlime_SetupJump(EnSlime* self) {
    if (self->actor.xzDistToPlayer > 120.0f) {
        self->actor.velocity.y = 11.0f;
        self->actor.speed = 5.0f;
        self->actor.gravity = -2.0f;
    } else {
        self->actor.velocity.y = 18.0f;
        self->actor.speed = 7.0f;
        self->actor.gravity = -3.5f;
    }
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->timer = 18;
    self->eyeTexIndex = EN_SLIME_EYETEX_OPEN;
    Math_StepToF(&self->actor.scale.x, 0.008f, 0.0025f);
    Math_StepToF(&self->actor.scale.y, 0.011f, 0.0025f);
    CopyF32(&self->actor.scale.z, &self->actor.scale.x);
    Actor_PlaySfx(&self->actor, NA_SE_EN_SLIME_JUMP);
    self->actionFunc = EnSlime_Jump;
}

void EnSlime_TurnToPlayer(EnSlime* self, PlayState* play) {
    s32 factorY;
    f32 scaleXZ;

    self->timer--;
    EnSlime_Blink(self);
    Math_ApproachS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 4, 0x1000);
    if (self->timer >= 0) {
        factorY = 12 - self->timer;
        scaleXZ = ((factorY * 0.04f) + 1.0f) * 0.01f;
        self->actor.scale.x = scaleXZ;
        self->actor.scale.y = (1.0f - (factorY * 0.05f)) * 0.01f;
        self->actor.scale.z = scaleXZ;
    }
    if (self->timer < -2) {
        EnSlime_SetupJump(self);
    }
}

static void EnSlime_SetupLand(EnSlime* self) {
    self->timer = 24;
    self->actor.scale.x = 0.0132f;
    self->actor.scale.y = 0.0074399994f;
    self->actor.scale.z = 0.0132f;
    self->actor.speed = 0.0f;
    self->actionFunc = EnSlime_Land;
}

void EnSlime_Jump(EnSlime* self, PlayState* play) {
    self->timer--;
    if (self->collider.base.atFlags & AT_HIT) {
        if (self->actor.speed > 0.0f) {
            self->actor.speed *= -1.2f;
            self->collider.base.atFlags &= ~AT_HIT;
        }
    }
    Math_StepToF(&self->actor.scale.x, 0.008f, 0.0025f);
    Math_StepToF(&self->actor.scale.y, 0.011f, 0.0025f);
    CopyF32(&self->actor.scale.z, &self->actor.scale.x);
    if ((self->actor.velocity.y < 0.0f) && (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
        EnSlime_SetupLand(self);
    }
}

void EnSlime_ReactToBluntHit(EnSlime* self, PlayState* play) {
    f32 timerFactor;
    f32 scale;

    EnSlime_Blink(self);
    self->timer--;
    Math_StepToF(&self->actor.speed, 0.0f, 1.0f);
    timerFactor = sqrtf(self->timer);
    if (self->timer <= 46) {
        scale = (((0.08f * timerFactor) * Math_CosF(self->timer * (2 * M_PIf / 8))) + 1.0f) * 0.01f;
        self->actor.scale.x = scale;
        self->actor.scale.z = scale;
    }
    if (self->timer == 24) {
        self->collider.base.acFlags |= AC_ON;
    }
    self->actor.scale.y = (((0.07f * timerFactor) * Math_SinF((f32)self->timer * (2 * M_PIf / 8))) + 1.0f) * 0.01f;
    self->actor.shape.rot.x = Rand_CenteredFloat(0x200) * timerFactor;
    self->actor.shape.rot.z = Rand_CenteredFloat(0x200) * timerFactor;

    if (self->timer == 0) {
        if (FUN_00503b04(&self->actor, &self->actor.home.pos) > self->distLimit) {
            EnSlime_SetupMoveToHome(self);
        } else if ((self->actor.xzDistToPlayer < 280.0f) && (Player_GetMask(play) != PLAYER_MASK_STONE)) {
            EnSlime_SetupTurnToPlayer(self);
        } else {
            EnSlime_SetupIdle(self);
        }
    }
}

#ifdef NON_MATCHING
static void EnSlime_SetupWaitForRevive(EnSlime* self) {
    self->actor.draw = NULL;
    self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    self->drawDmgEffAlpha = 0.0f;
    self->actor.gravity = 0.0f;
    self->actor.velocity.y = 0.0f;
    self->actor.speed = 0.0f;
    self->collider.base.ocFlags1 &= ~OC1_ON;
    self->timer = self->reviveTime;
    if (self->unk_2D4 != NULL) {
        FUN_005dfd80(self->unk_2D4);
    }
    self->actionFunc = EnSlime_WaitForRevive;
}

// effectPos sits at sp+36 (the game's sp+32), the splash's y sum and the bubbles' speeds take other VFP registers.
void EnSlime_Dead(EnSlime* self, PlayState* play) {
    s32 i;
    Vec3f velocity;
    Vec3f effectPos;
    f32 randFloat;
    s32 randSign;

    if (Math_StepToF(&self->actor.scale.x, 0.0f, 0.002f)) {
        CopyF32(&effectPos.x, &self->actor.world.pos.x);
        effectPos.y = self->actor.world.pos.y + 20.0f;
        CopyF32(&effectPos.z, &self->actor.world.pos.z);
        EffectSsGSplash_Spawn(play, &effectPos, NULL, NULL, 1, 800);

        for (i = 0; i < 15; i++) {
            randFloat = (Rand_ZeroOne() * 2.5f) + 2.0f;
            randSign = Rand_ZeroOne() < 0.5f ? -1 : 1;
            velocity.x = randFloat * randSign;

            randFloat = (Rand_ZeroOne() * 2.5f) + 2.0f;
            randSign = Rand_ZeroOne() < 0.5f ? -1 : 1;
            velocity.z = randFloat * randSign;

            velocity.y = (Rand_ZeroOne() * 6.0f) + 2.0f;
            EffectSsDtBubble_SpawnCustomColor(play, &effectPos, &velocity, &sEnSlimeBubbleAccel, &sBubblePrimColor,
                                              &sBubbleEnvColor, Rand_S16Offset(40, 20), 20, 0);
        }

        if (self->actor.params == EN_SLIME_TYPE_YELLOW) {
            Item_DropCollectible(play, &self->actor.world.pos, ITEM00_ARROWS_10);
        } else if (self->actor.params == EN_SLIME_TYPE_GREEN) {
            Item_DropCollectible(play, &self->actor.world.pos, ITEM00_MAGIC_JAR_SMALL);
        } else if (self->actor.params == EN_SLIME_TYPE_RED) {
            Item_DropCollectible(play, &self->actor.world.pos, ITEM00_RECOVERY_HEART);
        }
        EnSlime_SetupWaitForRevive(self);
    }
    CopyF32(&self->actor.scale.y, &self->actor.scale.x);
    CopyF32(&self->actor.scale.z, &self->actor.scale.x);
}
#endif

static void EnSlime_Thaw(EnSlime* self, PlayState* play) {
    if (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX) {
        self->drawDmgEffType = 0; // So it's not triggered again until Freeze has been called again.
        self->collider.base.colMaterial = COL_MATERIAL_NONE;
        self->drawDmgEffAlpha = 0.0f;
        Actor_SpawnIceEffects(play, &self->actor, self->bodyPartsPos, EN_SLIME_BODYPART_MAX, 2, 0.2f, 0.2f);
        self->actor.flags |= ACTOR_FLAG_HOOKSHOT_PULLS_ACTOR;
    }
}

void EnSlime_Stun(EnSlime* self, PlayState* play) {
    self->timer--;
    if (self->timer == 0) {
        EnSlime_Thaw(self, play);
        if (self->actor.colChkInfo.health == 0) {
            EnSlime_SetupDamaged(self, play, false);
        } else {
            self->actor.world.rot.y = self->actor.shape.rot.y;
            EnSlime_SetupMoveInDirection(self);
        }
    }
}

static void EnSlime_SetupDead(EnSlime* self) {
    self->collider.base.acFlags &= ~AC_ON;
    if (self->actor.velocity.y > 0.0f) {
        self->actor.velocity.y = 0.0f;
    }
    Actor_SetScale(&self->actor, 0.01f);
    self->actor.speed = 0.0f;
    self->actionFunc = EnSlime_Dead;
}

void EnSlime_Damaged(EnSlime* self, PlayState* play) {
    self->timer--;
    Math_StepToF(&self->actor.speed, 0.0f, 1.0f);
    if (!(self->timer % 8)) {
        self->wobbleRot.x = Rand_ZeroOne() * (M_PIf * 2);
        self->wobbleRot.z = Rand_ZeroOne() * (M_PIf * 2);
    }
    if (self->timer == 0) {
        if (self->actor.colChkInfo.health != 0) {
            self->collider.base.acFlags |= AC_ON;
            if ((self->actor.xzDistToPlayer < 280.0f) && (Player_GetMask(play) != PLAYER_MASK_STONE)) {
                EnSlime_SetupTurnToPlayer(self);
            } else {
                EnSlime_SetupIdle(self);
            }
        } else {
            SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 40, NA_SE_EN_SLIME_BREAK);
            EnSlime_SetupDead(self);
        }
    }
}

static void EnSlime_SetupRevive(EnSlime* self) {
    self->actor.draw = EnSlime_Draw;
    self->actor.colChkInfo.health = sColChkInfoInit.health;
    self->iceBlockTimer = ICE_BLOCK_UNUSED;
    Math_Vec3f_Copy(&self->actor.world.pos, &self->actor.home.pos);
    self->timer = 0;
    self->actor.colorFilterTimer = 0;
    self->actor.home.rot.y = self->actor.yawTowardsPlayer;
    Actor_PlaySfx(&self->actor, NA_SE_EN_SLIME_SURFACE);
    self->actor.gravity = -2.0f;
    if (self->unk_2D4 != NULL) {
        FUN_005dfc9c(self->unk_2D4);
    }
    self->actionFunc = EnSlime_Revive;
}

void EnSlime_WaitForRevive(EnSlime* self, PlayState* play) {
    if (self->timer == 0) {
        EnSlime_SetupRevive(self);
    } else {
        self->timer--;
    }
}

static void EnSlime_SetupIceBlock(EnSlime* self) {
    self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    self->actionFunc = EnSlime_IceBlock;
}

void EnSlime_SpawnIceBlock(EnSlime* self, PlayState* play) {
    s32 stepCheck;

    stepCheck = Math_StepToF(&self->actor.world.pos.x, self->wobbleRot.x, 10.0f);
    stepCheck &= Math_StepToF(&self->actor.world.pos.z, self->wobbleRot.z, 10.0f);

    self->actor.colorFilterTimer = 15;
    if (stepCheck) {
        self->actor.child =
            Actor_SpawnAsChild(&play->actorCtx, &self->actor, play, ACTOR_OBJ_ICEBLOCK, self->actor.world.pos.x,
                               self->actor.world.pos.y + 30.0f, self->actor.world.pos.z, 0, 0, 0, 0);
        if (self->actor.child != NULL) {
            self->actor.child->csId = self->actor.csId;
            EnSlime_SetupIceBlock(self);
        } else {
            self->actor.colorFilterTimer = 0;
            self->collider.base.acFlags |= AC_ON;
            self->iceBlockTimer = ICE_BLOCK_UNUSED;
            self->actor.gravity = -2.0f;
            self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
            EnSlime_SetupIdle(self);
        }
    }
}
}
