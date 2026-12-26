/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Knight/z_en_knight.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: SkelAnime_Update
 * and Animation_OnFrame are FUN_004cfab0 and FUN_004cfac0 (with a 2/3 frame step), Animation_MorphToPlayOnce and
 * Animation_GetLastFrame are MM3D's by-index FUN_00515538 and FUN_00240c08; the animations are indices, each from
 * one of two sets that unk_10C4 chooses; the neck sway's multiplication has its operands the other way round; and
 * the wait after the attack, timers[2], is mm's 150 to 300 frames times 1.5, rounded (20 to 30 frames a second).
 * EnKnight_SetupApproachPlayer is static (MM3D inlines it into EnKnight_TurnToPlayer) and stores speed before
 * actionFunc, where mm stores actionFunc first.
 * EnKnight_Strafe turns while timers[0] < 23 (mm's 15, times 1.5), and EnKnight_SetupTurnToPlayer, static because
 * MM3D inlines it there, sets timers[0] to 15 (mm's 10, times 1.5).
 * EnKnight_SpawnDustAtFeet is mm's.
 * EnKnight_FlyingHeadDone holds the invincibility for 8 frames (mm's 5) and the headless pause for 60 (mm's 40).
 * It reattaches the head at frame 51 (mm's 34) and starts the wait at frame 23 (mm's 15). The head actor lives on
 * PlayState, and timers[2] is mm's 100 to 250 frames times 1.5, rounded.
 */
#include "game/actors/En_Knight/z_en_knight.h"

extern "C" {

void EnKnight_BreathAttack(EnKnight* self, PlayState* play) {
    s16 yawDiff;

    FUN_004cfab0(&self->skelAnime);
    Math_ApproachZeroF(&self->actor.speed, 1.0f, 1.0f);
    Math_ApproachS(&self->actor.world.rot.y, self->yawToPlayer, 5, 0x500);

    yawDiff = self->yawToPlayer - self->actor.shape.rot.y;
    if (ABS_ALT(yawDiff) < 0x6000) {
        if (yawDiff > 0x3800) {
            self->neckYawTarget = 0x3800;
        } else if (yawDiff < -0x3800) {
            self->neckYawTarget = -0x3800;
        } else {
            self->neckYawTarget = yawDiff;
        }
    }

    switch (self->subAction) {
        case KNIGHT_SUB_ACTION_BREATH_ATTACK_0:
            if (FUN_004cfac0(&self->skelAnime, self->animEndFrame, 2.0f / 3)) {
                AnimationHeader* anim = KNIGHT_ANIM_IGOS_BREATH_ATTACK;

                self->subAction = KNIGHT_SUB_ACTION_BREATH_ATTACK_1;
                if (self->unk_10C4) {
                    anim = KNIGHT_ANIM_IGOS_BREATH_ATTACK_10C4;
                }
                Animation_MorphToLoop(&self->skelAnime, anim, 0.0f);
            }

            EnKnight_SpawnBreathEffects(self, play, 0x1600);
            break;

        case KNIGHT_SUB_ACTION_BREATH_ATTACK_1:
            EnKnight_SpawnBreathEffects(self, play, 0x1600);

            if (KREG(21) == 0) {
                self->neckYawTarget = Math_SinS(self->randTimer * (KREG(84) + 0x11DC)) * (KREG(85) * 0x800 + 0x1800) +
                                      self->neckYawTarget;
            }

            if (self->timers[0] == 0) {
                AnimationHeader* anim = KNIGHT_ANIM_IGOS_BREATH_ATTACK_STOP;

                self->subAction = KNIGHT_SUB_ACTION_BREATH_ATTACK_2;
                if (self->unk_10C4) {
                    anim = KNIGHT_ANIM_IGOS_BREATH_ATTACK_STOP_10C4;
                }
                FUN_00515538(&self->skelAnime, anim, -5.0f);
                self->animEndFrame = FUN_00240c08(&self->skelAnime, anim);
            }
            break;

        case KNIGHT_SUB_ACTION_BREATH_ATTACK_2:
            EnKnight_SpawnBreathEffects(self, play, 0x1600);

            if (FUN_004cfac0(&self->skelAnime, self->animEndFrame, 2.0f / 3)) {
                EnKnight_SetupWait(self, play);
                self->timers[2] = (Rand_ZeroFloat(150.0f) + 150.0f) * 3.0f / 2.0f + 0.5f;
            }
            break;
    }

    self->canRetreat = true;
}

static void EnKnight_SetupApproachPlayer(EnKnight* self, PlayState* play) {
    AnimationHeader* anim = KNIGHT_ANIM_SLOW_WALK_SHIELDING;

    if (self->unk_10C4) {
        anim = KNIGHT_ANIM_SLOW_WALK_SHIELDING_10C4;
    }
    Animation_MorphToLoop(&self->skelAnime, anim, -5.0f);
    self->actor.speed = 0.0f;
    self->actionFunc = EnKnight_ApproachPlayer;
}

void EnKnight_TurnToPlayer(EnKnight* self, PlayState* play) {
    s16 yawDiff;

    FUN_004cfab0(&self->skelAnime);

    yawDiff = self->yawToPlayer - self->actor.shape.rot.y;
    if (yawDiff > 0x3800) {
        self->neckYawTarget = 0x3800;
    } else if (yawDiff < -0x3800) {
        self->neckYawTarget = -0x3800;
    } else {
        self->neckYawTarget = yawDiff;
    }

    if (self->timers[0] == 0) {
        EnKnight_SetupApproachPlayer(self, play);
    }

    Math_ApproachZeroF(&self->actor.speed, 1.0f, 1.0f);
    self->neckRotationMaxStep = 0x3000;
    self->neckRotationStepScale = 2;
    self->canRetreat = true;
}

static void EnKnight_SetupTurnToPlayer(EnKnight* self, PlayState* play) {
    self->actionFunc = EnKnight_TurnToPlayer;
    self->timers[0] = 15;
}

void EnKnight_Strafe(EnKnight* self, PlayState* play) {
    s16 yawDiff;

    FUN_004cfab0(&self->skelAnime);

    Math_ApproachZeroF(&self->actor.speed, 1.0f, 1.0f);
    if (self->timers[0] < 23) {
        Math_ApproachS(&self->actor.world.rot.y, self->strafeTarget, 2, self->strafeMaxStep);
        Math_ApproachS(&self->strafeMaxStep, 0x800, 1, 0x200);
    }

    yawDiff = self->yawToPlayer - self->actor.shape.rot.y;
    if (ABS_ALT(yawDiff) < 0x6000) {
        EnKnight_SetupTurnToPlayer(self, play);
    } else if (self->timers[0] == 0) {
        EnKnight_SetupWait(self, play);
    }

    self->neckRotationMaxStep = 0x3000;
    self->neckRotationStepScale = 2;
}

static Color_RGBA8 sDustPrimColor = { 60, 50, 20, 255 };
static Color_RGBA8 sDustEnvColor = { 40, 30, 30, 255 };

void EnKnight_SpawnDustAtFeet(EnKnight* self, PlayState* play, u8 timerMask) {
    u8 i;
    Vec3f pos;
    Vec3f velocity;
    Vec3f accel;

    if (!(self->randTimer & timerMask) && !self->isHeadless &&
        ((self->animMovementX > 1.0f) || (self->animMovementZ > 1.0f) || (timerMask == 0) ||
         (self->actor.speed > 1.0f))) {
        for (i = 0; i < ARRAY_COUNT(self->feetPositions); i++) {
            velocity.x = Rand_CenteredFloat(3.0f);
            velocity.y = Rand_ZeroFloat(1.0f);
            velocity.z = Rand_CenteredFloat(3.0f);
            accel.y = -0.1f;
            accel.x = accel.z = 0.0f;
            pos.x = self->feetPositions[i].x + Rand_CenteredFloat(10.0f);
            pos.y = (Rand_ZeroFloat(5.0f) + self->actor.floorHeight) - 5.0f;
            pos.z = self->feetPositions[i].z + Rand_CenteredFloat(10.0f);
            func_800B0EB0(play, &pos, &velocity, &accel, &sDustPrimColor, &sDustEnvColor,
                          Rand_ZeroFloat(80.0f) + 150.0f, 10, Rand_ZeroFloat(5.0f) + 14.0f);
        }
    }
}

#ifdef NON_MATCHING
// 4 off. The play speed is stored before the sub-action. The 2 and the 60 are in r1 and r0; the game uses r2 and r1.
void EnKnight_FlyingHeadDone(EnKnight* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    self->invincibilityTimer = 8;
    FUN_004cfab0(&self->skelAnime);
    Math_ApproachZeroF(&self->actor.speed, 1.0f, 1.0f);

    switch (self->subAction) {
        case KNIGHT_SUB_ACTION_FLYING_HEAD_DONE_1:
            self->skelAnime.unk_3C.playSpeed = 1.0f;
            self->subAction = KNIGHT_SUB_ACTION_FLYING_HEAD_DONE_2;
            self->timers[0] = 60;
        case KNIGHT_SUB_ACTION_FLYING_HEAD_DONE_2:
            if (self->timers[0] == 51) {
                self->isHeadless = false;
                Actor_Kill(&play->sIgosHeadInstance->actor);
                play->sIgosHeadInstance = NULL;
                self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
                player->focusActor = &self->actor;
                play->actorCtx.tatlHoverActor = &self->actor;
                play->actorCtx.reticleActor = &self->actor;
            }

            if (self->timers[0] == 23) {
                EnKnight_SetupWait(self, play);
                self->timers[2] = (Rand_ZeroFloat(100.0f) + 150.0f) * 3.0f / 2.0f + 0.5f;
            }
            break;

        case KNIGHT_SUB_ACTION_FLYING_HEAD_DONE_0:
            break;
    }
}
#endif
}
