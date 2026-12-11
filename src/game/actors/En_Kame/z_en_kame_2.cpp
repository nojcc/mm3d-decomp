/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Kame/z_en_kame.c: EnKame_Update, which
 * calls EnKame_SetupPrepareToAttack (z_en_kame.cpp) out of line, where armcc would inline it in one unit. Body
 * as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's names: CollisionCheck_SetOC
 * and Actor_WorldDistXZToPoint are FUN_002130a4 and FUN_00503b04, and the frozen steam's sound is
 * NA_SE_EV_ICE_FREEZE where mm passes NA_SE_EV_ICE_FREEZE - SFX_FLAG. EnKame_Blink and EnKame_SetAttackSpeed
 * are static: MM3D inlines them (z_en_kame.cpp has its own EnKame_SetAttackSpeed for
 * EnKame_SetupPrepareToAttack). Also EnKame_RetreatIntoShell and EnKame_Attack, which call
 * EnKame_SetupPrepareToAttack out of line and inline EnKame_SetupEmergeFromShell (static; it plays its animation by
 * index, FUN_00515538 being Animation_MorphToPlayOnce). EnKame_RetreatIntoShell reads the current frame once through
 * FUN_004d19ec into a local where mm reads snapperSkelAnime.curFrame in each expression. EnKame_EmergeFromShell
 * reads the frame the same way and calls EnKame_SetupWalk out of line. */
#include "game/actors/En_Kame/z_en_kame.h"

extern "C" {

static void EnKame_Blink(EnKame* self) {
    if (self->eyeIndex != EN_KAME_EYE_OPEN) {
        self->eyeIndex++;
        if (self->eyeIndex == EN_KAME_EYE_MAX) {
            self->eyeIndex = EN_KAME_EYE_OPEN;
        }
    } else if (Rand_ZeroOne() < 0.05f) {
        self->eyeIndex = EN_KAME_EYE_HALF_CLOSING;
    }
}

static void EnKame_SetAttackSpeed(EnKame* self) {
    self->actor.speed = self->angularVelocityY * (5.0f / 0x1D80);
    self->actor.shape.rot.z = self->angularVelocityY * (13.0f / 118.0f);
}

void EnKame_Update(Actor* thisx, PlayState* play) {
    EnKame* self = (EnKame*)thisx;

    EnKame_Blink(self);

    DECR(self->voiceTimer);

    EnKame_UpdateDamage(self, play);

    if ((self->collider.base.atFlags & AT_HIT) && (self->collider.base.atFlags & AT_BOUNCED)) {
        self->collider.base.atFlags &= ~(AT_BOUNCED | AT_HIT);
        EnKame_SetupPrepareToAttack(self);
        if (FUN_00503b04(&self->actor, &self->targetPos) < 50.0f) {
            self->collider.base.atFlags &= ~AT_ON;
        }

        self->angularVelocityY = 0x3B00;
        EnKame_SetAttackSpeed(self);
    }

    self->actionFunc(self, play);

    Actor_MoveWithGravity(&self->actor);
    Actor_UpdateBgCheckInfo(play, &self->actor, 40.0f, 60.0f, 40.0f,
                            UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_2 | UPDBGCHECKINFO_FLAG_4 |
                                UPDBGCHECKINFO_FLAG_8 | UPDBGCHECKINFO_FLAG_10);

    // When the Snapper is in the middle of the animation where it's flipping upright,
    // setting the focus and updating the collider is handled in EnKame_Draw instead.
    if (self->actor.shape.shadowDraw != NULL) {
        Actor_SetFocus(&self->actor, 25.0f);
        Collider_UpdateCylinder(&self->actor, &self->collider);
    }

    if (self->collider.base.atFlags & AT_ON) {
        CollisionCheck_SetAT(play, &play->colChkCtx, &self->collider.base);
    }

    if (self->collider.base.acFlags & AC_ON) {
        CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
    }

    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);

    if (self->drawDmgEffAlpha > 0.0f) {
        if (self->drawDmgEffType != ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX) {
            Math_StepToF(&self->drawDmgEffAlpha, 0.0f, 0.05f);
            self->drawDmgEffScale = (self->drawDmgEffAlpha + 1.0f) * 0.3f;
            self->drawDmgEffScale = CLAMP_MAX(self->drawDmgEffScale, 0.6f);
        } else if (!Math_StepToF(&self->drawDmgEffFrozenSteamScale, 0.6f, 15.0f * 0.001f)) {
            Actor_PlaySfx_Flagged(&self->actor, NA_SE_EV_ICE_FREEZE);
        }
    }
}

static void EnKame_SetupEmergeFromShell(EnKame* self) {
    self->actor.draw = EnKame_Draw;
    FUN_00515538(&self->snapperSkelAnime, ENKAME_ANIM_EMERGE_FROM_SHELL, -3.0f);
    self->actor.speed = 0.0f;
    self->limbScaleY = 0.1f;
    self->limbScaleXZ = 1.0f;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->actionFunc = EnKame_EmergeFromShell;
}

void EnKame_RetreatIntoShell(EnKame* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (SkelAnime_Update(&self->snapperSkelAnime)) {
        if ((Player_GetMask(play) != PLAYER_MASK_STONE) && !(player->stateFlags1 & PLAYER_STATE1_800000) &&
            ((self->timer == 0) || (self->actor.xzDistToPlayer < 120.0f))) {
            EnKame_SetupPrepareToAttack(self);
        } else {
            self->timer--;
            if (self->timer == 0) {
                EnKame_SetupEmergeFromShell(self);
            }
        }
    } else {
        f32 curFrame = FUN_004d19ec(&self->snapperSkelAnime);

        if (curFrame > 2.0f) {
            self->limbScaleY = 1.5f - ((curFrame - 2.0f) * (7.0f / 30));
            self->limbScaleXZ = 1.5f - ((curFrame - 2.0f) * (1.0f / 12));
        } else {
            self->limbScaleY = (0.25f * curFrame) + 1.0f;
            self->limbScaleXZ = (0.25f * curFrame) + 1.0f;
        }
    }
}

void EnKame_Attack(EnKame* self, PlayState* play) {
    self->actor.shape.rot.y += self->angularVelocityY;
    EnKame_ProcessAttackEffects(self, play);

    if (self->targetAngularVelocityY == -1) {
        s32 absYawToTarget;
        s16 yawToTarget = FUN_004e81c4(&self->actor, &self->targetPos) - self->actor.world.rot.y;

        absYawToTarget = ABS_ALT(yawToTarget);

        if ((self->actor.bgCheckFlags & BGCHECKFLAG_WALL) || (absYawToTarget > 0x3000) ||
            (FUN_00503b04(&self->actor, &self->targetPos) < 50.0f)) {
            s8 pad;

            if (self->targetPos.y < self->actor.home.pos.y) {
                self->targetAngularVelocityY = 0x300;
            } else {
                self->targetAngularVelocityY = 0;
            }
        }
        return;
    }

    if (Math_ScaledStepToS(&self->angularVelocityY, self->targetAngularVelocityY,
                           (s32)(self->angularVelocityY * 0.09f) + 45)) {
        if (self->targetAngularVelocityY == 0) {
            if (self->spikesScale >= 1.0f) {
                Actor_PlaySfx(&self->actor, NA_SE_EN_PAMET_CUTTER_OFF);
            }

            self->spikesScale -= 0.1f;
            self->collider.base.atFlags &= ~AT_ON;
            if (self->spikesScale < 0.5f) {
                self->actor.flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED;
                EnKame_SetupEmergeFromShell(self);
            }
        } else {
            EnKame_SetupPrepareToAttack(self);
        }
    }

    EnKame_SetAttackSpeed(self);
}

void EnKame_EmergeFromShell(EnKame* self, PlayState* play) {
    if (SkelAnime_Update(&self->snapperSkelAnime)) {
        EnKame_SetupWalk(self);
    } else {
        f32 curFrame = FUN_004d19ec(&self->snapperSkelAnime);

        if (curFrame > 7.0f) {
            self->limbScaleY = 1.5f - ((curFrame - 7.0f) * (1.0f / 6));
            self->limbScaleXZ = 1.5f - ((curFrame - 7.0f) * (1.0f / 6));
        } else {
            self->limbScaleY = (0.2f * curFrame) + 0.1f;
            self->limbScaleXZ = ((1.0f / 14) * curFrame) + 1.0f;
        }
    }
}
}
