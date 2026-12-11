/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Kame/z_en_kame.c.
 * `this` is `self` in C++ as in zeldaret/oot3d. MM3D plays the death animation by its index and sets a color filter of
 * its own (intensity 160 for 21 frames, where mm has 255 for 20). EnKame_SetupWalk plays the walk animation by its
 * index too, reads its last frame with FUN_00240c08, and scales the walk timer to 30 fps (x3/2, rounded).
 * EnKame_SetupPrepareToAttack waits 23 frames where mm waits 15, and stores spikesScale before angularVelocityY and
 * the speed before the timer (mm's order is the other way round in both). EnKame_SetAttackSpeed is static: MM3D
 * inlines it. EnKame_Idle and EnKame_Walk inline EnKame_SetupRetreatIntoShell (static), which plays its animation
 * by index and stores the speed, the limb scales and then the timer, where mm stores the timer first and the speed
 * last; EnKame_Idle also inlines EnKame_SetupWalk. Animation_OnFrame is FUN_0022dc60(&skelAnime, frame, 2.0f / 3),
 * Actor_WorldDistXZToPoint and Actor_WorldYawTowardPoint are FUN_00503b04 and FUN_004e81c4. EnKame_Idle's voice
 * timer is 60 where mm's is 40 (x3/2); EnKame_Walk's second footstep stays at frame 15, unscaled.
 * EnKame_Struggle inlines EnKame_SetupFlipUpright (static) and plays its animations by index. */
#include "game/actors/En_Kame/z_en_kame.h"

extern "C" {

void EnKame_SetupDead(EnKame* self, PlayState* play) {
    FUN_00512ba4(&self->snapperSkelAnime, ENKAME_ANIM_DEATH);
    Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_RED, 160, COLORFILTER_BUFFLAG_OPA, 21);
    self->collider.base.acFlags &= ~AC_ON;
    self->collider.base.atFlags &= ~AT_ON;
    self->collider.base.atFlags &= ~(AC_HARD | AC_HIT);
    self->actor.velocity.y = 15.0f;
    self->actor.speed = 1.5f;

    // This allows callers of this function to skip the "finishing blow" screen flash and game freeze as well
    // as the rotation that happens if the Snapper is killed by a projectile. Only EnKame_Stunned calls this
    // while passing NULL instead of play; in practice, this means that the only way to skip this code is to
    // kill the Snapper with an Ice Arrow, since that's the only attack that both stuns it and deals damage.
    if (play != NULL) {
        Enemy_StartFinishingBlow(play, &self->actor);
        if (self->actor.draw == EnKame_DrawSpikedSnapper) {
            self->actor.draw = EnKame_Draw;
        } else {
            func_800BE504(&self->actor, &self->collider);
        }
    }

    self->actor.bgCheckFlags &= ~BGCHECKFLAG_GROUND;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    Actor_PlaySfx(&self->actor, NA_SE_EN_PAMET_DEAD);
    self->timer = 0;
    self->actionFunc = EnKame_Dead;
}

void EnKame_SetupWalk(EnKame* self) {
    Animation_MorphToLoop(&self->snapperSkelAnime, ENKAME_ANIM_WALK, -5.0f);
    self->actor.speed = 0.5f;
    self->timer =
        FUN_00240c08(&self->snapperSkelAnime, ENKAME_ANIM_WALK) * ((s32)Rand_ZeroFloat(5.0f) + 3) * 3.0f / 2.0f + 0.5f;
    self->targetRotY = self->actor.shape.rot.y;
    self->collider.base.acFlags |= (AC_HARD | AC_ON);
    self->collider.base.colMaterial = COL_MATERIAL_HARD;
    self->actionFunc = EnKame_Walk;
}

static void EnKame_SetAttackSpeed(EnKame* self) {
    self->actor.speed = self->angularVelocityY * (5.0f / 0x1D80);
    self->actor.shape.rot.z = self->angularVelocityY * (13.0f / 118.0f);
}

void EnKame_SetupPrepareToAttack(EnKame* self) {
    if (self->actor.draw == EnKame_Draw) {
        self->actor.draw = EnKame_DrawSpikedSnapper;
        self->spikesScale = 0.5f;
        self->angularVelocityY = 0x3B00;
        EnKame_SetAttackSpeed(self);
        self->actor.speed = 0.0f;
        self->timer = 23;
        Actor_PlaySfx(&self->actor, NA_SE_EN_PAMET_CUTTER_ON);
        self->targetPos.y = self->actor.home.pos.y - 100.0f;
    } else {
        self->actor.world.rot.y = FUN_004e81c4(&self->actor, &self->actor.home.pos);
        Math_Vec3f_Copy(&self->targetPos, &self->actor.home.pos);
        self->timer = 0;
    }

    self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    self->actionFunc = EnKame_PrepareToAttack;
}

static void EnKame_SetupRetreatIntoShell(EnKame* self) {
    FUN_00515538(&self->snapperSkelAnime, ENKAME_ANIM_RETREAT_INTO_SHELL, -3.0f);
    self->actor.speed = 0.0f;
    self->limbScaleY = 1.0f;
    self->limbScaleXZ = 1.0f;
    self->timer = 0;

    if (self->voiceTimer == 0) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_PAMET_VOICE);
    }

    self->actionFunc = EnKame_RetreatIntoShell;
}

void EnKame_Idle(EnKame* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (FUN_0022dc60(&self->snapperSkelAnime, 10.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_PAMET_VOICE);
        self->voiceTimer = 60;
    }

    if ((Player_GetMask(play) != PLAYER_MASK_STONE) && !(player->stateFlags1 & PLAYER_STATE1_800000) &&
        (self->actor.xzDistToPlayer < 240.0f)) {
        EnKame_SetupRetreatIntoShell(self);
    } else if (SkelAnime_Update(&self->snapperSkelAnime)) {
        EnKame_SetupWalk(self);
    }
}

void EnKame_Walk(EnKame* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if ((Player_GetMask(play) != PLAYER_MASK_STONE) && !(player->stateFlags1 & PLAYER_STATE1_800000) &&
        (self->actor.xzDistToPlayer < 240.0f)) {
        EnKame_SetupRetreatIntoShell(self);
        return;
    }

    SkelAnime_Update(&self->snapperSkelAnime);

    if (self->targetRotY != self->actor.shape.rot.y) {
        Math_ScaledStepToS(&self->actor.shape.rot.y, self->targetRotY, 0x100);
        self->actor.world.rot.y = self->actor.shape.rot.y;
    } else if (FUN_00503b04(&self->actor, &self->actor.home.pos) > 40.0f) {
        self->targetRotY = FUN_004e81c4(&self->actor, &self->actor.home.pos) + ((s32)Rand_Next() >> 0x14);
    }

    self->timer--;
    if (self->timer == 0) {
        EnKame_SetupIdle(self);
    } else if (FUN_0022dc60(&self->snapperSkelAnime, 0.0f, 2.0f / 3) ||
               FUN_0022dc60(&self->snapperSkelAnime, 15.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_PAMET_WALK);
    }
}

void EnKame_ProcessAttackEffects(EnKame* self, PlayState* play) {
    static Vec3fCtor sVelocity(0.0f, 0.75f, 0.0f);
    static Color_RGBA8 sSnowPrimColor = { 250, 250, 250, 255 };
    static Color_RGBA8 sSnowEnvColor = { 180, 180, 180, 255 };

    if ((self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) && (self->actor.speed >= 3.0f)) {
        if ((play->gameplayFrames % 2) == 0) {
            s32 surfaceMaterial = FUN_00237588(&play->colCtx, self->actor.floorPoly, self->actor.floorBgId);

            if ((surfaceMaterial == SURFACE_MATERIAL_DIRT) || (surfaceMaterial == SURFACE_MATERIAL_SAND)) {
                func_800B1210(play, &self->actor.world.pos, &sVelocity, &gZeroVec3f, 550, 100);
            } else if (surfaceMaterial == SURFACE_MATERIAL_SNOW) {
                func_800B0DE0(play, &self->actor.world.pos, &sVelocity, &gZeroVec3f, &sSnowPrimColor, &sSnowEnvColor,
                              550, 100);
            }
        }
    }

    if (self->angularVelocityY > 0x1200) {
        Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_PAMET_ROLL);
    }
}

static void EnKame_SetupFlipUpright(EnKame* self) {
    FUN_00515538(&self->snapperSkelAnime, ENKAME_ANIM_FLIP_UPRIGHT, -3.0f);
    Actor_PlaySfx(&self->actor, NA_SE_EN_PAMET_WAKEUP);
    self->actionFunc = EnKame_FlipUpright;
}

void EnKame_Struggle(EnKame* self, PlayState* play) {
    if (self->timer > 0) {
        self->timer--;
        if (SkelAnime_Update(&self->snapperSkelAnime)) {
            if (Rand_ZeroOne() > 0.5f) {
                FUN_0050f550(&self->snapperSkelAnime, ENKAME_ANIM_WIGGLE_LEGS);
            } else {
                FUN_0050f550(&self->snapperSkelAnime, ENKAME_ANIM_FAIL_TO_FLIP);
                Actor_PlaySfx(&self->actor, NA_SE_EN_PAMET_ROAR);
            }
        }
    } else {
        EnKame_SetupFlipUpright(self);
    }
}
}
