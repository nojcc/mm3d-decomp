/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bat/z_en_bat.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: the bat has a
 * skeleton, so EnBat_StepAnimation updates it and plays the flap sound on frame 4 (FUN_0022dc60), the dive timer is 450
 * (mm's 300), mm's file-level sNumberAttacking is PlayState.unk_CEC0 (so EnBat_SetupDiveAttack takes play), mm's
 * `home.y + 100 < world.y` is written `world.y > home.y + 100`, and the dive setup sets the speed first. In
 * EnBat_Stunned and EnBat_SetupFlyIdle, scaled for 30 fps: the idle timer is 150 (mm's 100), the color filter 60
 * frames (mm's 40) and drawDmgEffAlpha 3.0f (mm's 2.0f). EnBat_StepAnimation, EnBat_SetupDiveAttack and
 * EnBat_SetupFlyIdle are static (MM3D inlines them). EnBat_Die counts the timer down and updates the skeleton where
 * mm sets colorFilterTimer to 40 and spins the bat while it falls (unless frozen), and passes func_800B3030 MM3D's
 * last argument 11. FUN_0031c1d0 is mm's EnBat_Destroy, the destroy slot of the profile at 0x670C68; MM3D also frees
 * the skeleton (FUN_001fd148, 0x31C1F0). */
#include "game/actors/En_Bat/z_en_bat.h"

extern "C" {

void FUN_0031c1d0(Actor* thisx, PlayState* play) {
    EnBat* self = (EnBat*)thisx;

    Collider_DestroySphere(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
}

static void EnBat_StepAnimation(EnBat* self) {
    self->skelAnime.unk_3C.playSpeed = 1.0f;
    SkelAnime_Update(&self->skelAnime);
    if (FUN_0022dc60(&self->skelAnime, 4.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_BAT_FLY);
    }
}

static void EnBat_SetupDiveAttack(EnBat* self, PlayState* play) {
    self->actor.speed = 4.0f;
    self->collider.base.atFlags |= AT_ON;
    self->timer = 450;
    play->unk_CEC0++;
    self->actionFunc = EnBat_DiveAttack;
}

void EnBat_FlyIdle(EnBat* self, PlayState* play) {
    s32 finishedRotStep;

    EnBat_StepAnimation(self);

    finishedRotStep = Math_ScaledStepToS(&self->actor.shape.rot.y, self->yawTarget, 0x300);

    if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
        self->actor.bgCheckFlags &= ~BGCHECKFLAG_WALL;
        self->yawTarget = self->actor.wallYaw;
    } else if (Math3D_Dist2DSq(self->actor.world.pos.x, self->actor.world.pos.z, self->actor.home.pos.x,
                               self->actor.home.pos.z) > SQ(300.0f)) {
        self->yawTarget = FUN_004e81c4(&self->actor, &self->actor.home.pos);
    } else if (finishedRotStep && (Rand_ZeroOne() < 0.015f)) {
        self->yawTarget =
            self->actor.shape.rot.y + (((s32)(0x1000 * Rand_ZeroOne()) + 0x1000) * ((Rand_ZeroOne() < 0.5f) ? -1 : 1));
    }

    finishedRotStep = Math_ScaledStepToS(&self->actor.shape.rot.x, self->pitchTarget, 0x100);

    if ((self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) || (self->actor.depthInWater > -40.0f)) {
        self->pitchTarget = -0x1000;
    } else if (self->actor.world.pos.y < (self->actor.home.pos.y - 100.0f)) {
        self->pitchTarget = -((s32)(0x800 * Rand_ZeroOne()) + 0x800);
    } else if (self->actor.world.pos.y > (self->actor.home.pos.y + 100.0f)) {
        self->pitchTarget = (s32)(0x800 * Rand_ZeroOne()) + 0x800;
    } else if ((finishedRotStep) && (Rand_ZeroOne() < 0.015f)) {
        self->pitchTarget += (s16)(((s32)(0x400 * Rand_ZeroOne()) + 0x400) * ((Rand_ZeroOne() < 0.5f) ? -1 : 1));
        self->pitchTarget = CLAMP(self->pitchTarget, -0x1000, 0x1000);
    }

    if (self->timer != 0) {
        self->timer--;
    }
    if ((self->actor.xzDistToPlayer < 300.0f) && (self->timer == 0) && (Player_GetMask(play) != PLAYER_MASK_STONE) &&
        (play->unk_CEC0 < BAD_BAT_MAX_NUMBER_ATTACKING) &&
        (!(self->paramFlags & BAD_BAT_PARAMFLAG_CHECK_HEIGHTREL) || (fabsf(self->actor.playerHeightRel) < 150.0f))) {
        EnBat_SetupDiveAttack(self, play);
    }
}

static void EnBat_SetupFlyIdle(EnBat* self) {
    self->timer = 150;
    self->collider.base.acFlags |= AC_ON;
    self->actor.speed = 3.5f;
    self->actionFunc = EnBat_FlyIdle;
}

void EnBat_Stunned(EnBat* self, PlayState* play) {
    Math_ScaledStepToS(&self->actor.shape.rot.x, 0, 0x100);
    if ((self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) || (self->actor.floorHeight == BGCHECK_Y_MIN)) {
        if (self->timer != 0) {
            self->timer--;
        }
        if (self->timer == 0) {
            EnBat_SetupFlyIdle(self);
        }
    } else {
        self->actor.colorFilterTimer = 60;
        if (self->drawDmgEffAlpha > 0.0f) {
            self->drawDmgEffAlpha = 3.0f;
        }
    }
}

void EnBat_Die(EnBat* self, PlayState* play) {
    Math_StepToF(&self->actor.speed, 0.0f, 0.5f);
    DECR(self->timer);
    SkelAnime_Update(&self->skelAnime);

    if (!(self->actor.flags & ACTOR_FLAG_ATTACHED_TO_ARROW)) {
        if ((self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) || (self->actor.floorHeight == BGCHECK_Y_MIN)) {
            if (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX) {
                Actor_SpawnIceEffects(play, &self->actor, self->bodyPartsPos, BAD_BAT_BODYPART_MAX, 2, 0.2f, 0.2f);
            }

            func_800B3030(play, &self->actor.world.pos, &gZeroVec3f, &gZeroVec3f, 100, 0, 0, 11);
            SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 11, NA_SE_EN_EXTINCT);
            Actor_Kill(&self->actor);

            if (self->actor.room == -1) {
                Actor* enemy = NULL;

                // Search for other EnBats. If find none, set switch flag.
                do {
                    enemy = SubS_FindActor(play, enemy, ACTORCAT_ENEMY, ACTOR_EN_BAT);
                    if (enemy != NULL) {
                        if (enemy != &self->actor) {
                            break;
                        }
                        enemy = enemy->next;
                    }
                } while (enemy != NULL);

                if (enemy == NULL) {
                    Flags_SetSwitch(play, self->switchFlag);
                }
            }
        }
    }
}
}
