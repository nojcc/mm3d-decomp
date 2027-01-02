/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Knight/z_en_knight.c.
 * FUN_002517ac (0x2517AC): mm's EnKnight_GetBackUp. MM3D scales the count the timer must pass by 3/2 (0x251810 to
 * 0x251840), gives sThinKnightInstance the params 199 (0x251870), so the params are chosen before the call where mm
 * has a ?: among the arguments, and, in place of mm's loop over the limbs, copies the whole of jointTable and of
 * morphTable (0x2518C0 to 0x2518EC).
 * EnKnight_Retreat (0x54BDCC), with mm's EnKnight_SetupStrafe static and inlined. Animations are indices from the set
 * unk_10C4 chooses; sMirRayInstance is kept in PlayState (0x54BEF0); the two timers are mm's at 30 frames a second
 * (0x54C114 to 0x54C134, 0x54C1A0); the shield's light grows while lightRayDamageTimer is 8 or more, which mm writes
 * > 7 (0x54C050). */
#include "game/actors/En_Knight/z_en_knight.h"
#include "game/actors/Mir_Ray3/z_mir_ray3.h"
#include "z3Dregs.h"

extern "C" {

static void EnKnight_SetupStrafe(EnKnight* self, PlayState* play, s16 strafeAngle) {
    s32 anim = 92;

    self->actionFunc = EnKnight_Strafe;
    if (self->unk_10C4) {
        anim = 37;
    }
    FUN_00515538(&self->skelAnime, anim, -2.0f);

    if (Rand_ZeroOne() < 0.5f) {
        self->strafeTarget = self->actor.shape.rot.y + strafeAngle;
        self->neckYawTarget = 0x3800;
    } else {
        self->strafeTarget = self->actor.shape.rot.y - strafeAngle;
        self->neckYawTarget = -0x3800;
    }

    self->strafeMaxStep = (strafeAngle == 0x4000) ? 0 : 0x800;
    self->timers[0] = 30;
}

void FUN_002517ac(EnKnight* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    self->neckYawTarget = 0;
    Math_ApproachF(&self->shadowAlphaFactor, 180.0f, 1.0f, 10.0f);

    if (self->timers[0] == 0) {
        EnKnight_SetupWait(self, play);
    }

    if ((self->timers[0] > (s16)((BREG(74) + 10) * 3.0f * 0.5f + 0.5f)) && !(self->randTimer & (BREG(76) + 3))) {
        EnKnight* afterImage;
        s32 params;

        if (self == play->sIgosInstance) {
            params = EN_KNIGHT_PARAM_IGOS_BODY_AFTERIMAGE;
        } else if (self == play->sThinKnightInstance) {
            params = 199;
        } else {
            params = EN_KNIGHT_PARAM_KNIGHT_BODY_AFTERIMAGE;
        }
        afterImage = (EnKnight*)Actor_SpawnAsChild(
            &play->actorCtx, &self->actor, play, ACTOR_EN_KNIGHT, self->actor.world.pos.x, self->actor.world.pos.y,
            self->actor.world.pos.z, self->actor.world.rot.x, self->actor.world.rot.y, self->actor.world.rot.z, params);

        if (afterImage != NULL) {
            memcpy(afterImage->jointTable, self->jointTable, sizeof(self->jointTable));
            memcpy(afterImage->morphTable, self->morphTable, sizeof(self->morphTable));
        }
    }
}

void EnKnight_Retreat(EnKnight* self, PlayState* play) {
    f32 dx;
    f32 dz;

    FUN_004cfab0(&self->skelAnime);
    self->neckYawTarget = 0;

    switch (self->subAction) {
        case KNIGHT_SUB_ACTION_RETREAT_0:
            Math_ApproachF(&self->actor.speed, 5.0f, 1.0f, 1.0f);
            dx = self->retreatTowards.x - self->actor.world.pos.x;
            dz = self->retreatTowards.z - self->actor.world.pos.z;
            Math_ApproachS(&self->actor.world.rot.y, Math_Atan2S_XY(dz, dx), 5, 0xA00);

            if (FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 5.0f, 2.0f / 3)) {
                Actor_PlaySfx(&self->actor, self->walkSfx);
            }

            EnKnight_SpawnDustAtFeet(self, play, 3);

            if (self->retreatWhileShielding &&
                (((play->sMirRayInstance != NULL) && (play->sMirRayInstance->unk_354 < 0.1f)) ||
                 (BREG(70) + 300.0f < self->actor.xzDistToPlayer) || (self->lightRayDamageTimer != 0))) {
                if (self->lightRayDamageTimer != 0) {
                    s32 anim = 89;

                    self->subAction = KNIGHT_SUB_ACTION_RETREAT_3;
                    self->drawDmgEffState = 30;
                    if (self->unk_10C4) {
                        anim = 34;
                    }
                    Animation_MorphToLoop(&self->skelAnime, anim, -2.0f);
                    self->animEndFrame = FUN_00240c08(&self->skelAnime, anim);
                    Actor_PlaySfx(&self->actor, NA_SE_EN_STAL_FREEZE_LIGHTS);
                } else {
                    s32 anim = KNIGHT_ANIM_IDLE;

                    self->subAction = KNIGHT_SUB_ACTION_RETREAT_1;
                    if (self->unk_10C4) {
                        anim = KNIGHT_ANIM_IDLE_10C4;
                    }
                    Animation_MorphToLoop(&self->skelAnime, anim, -5.0f);
                    self->animEndFrame = 1000.0f;
                }
            }
            break;

        case KNIGHT_SUB_ACTION_RETREAT_1:
            if (self->lightRayDamageTimer != 0) {
                s32 anim = 61;

                self->subAction = KNIGHT_SUB_ACTION_RETREAT_2;
                if (self->unk_10C4) {
                    anim = 6;
                }
                FUN_00515538(&self->skelAnime, anim, -2.0f);
                Actor_PlaySfx(&self->actor, self->pauseSfx);
            }
            goto common_case;

        case KNIGHT_SUB_ACTION_RETREAT_2:
            if (self->lightRayDamageTimer == 0) {
                s32 anim = KNIGHT_ANIM_IDLE;

                self->subAction = KNIGHT_SUB_ACTION_RETREAT_1;
                if (self->unk_10C4) {
                    anim = KNIGHT_ANIM_IDLE_10C4;
                }
                Animation_MorphToLoop(&self->skelAnime, anim, -5.0f);
            }

            if (self->lightRayDamageTimer >= 8) {
                Math_ApproachF(&self->shieldLightReflectionScale, 1.0f, 1.0f, 0.5f);
            }
            goto common_case;

        case KNIGHT_SUB_ACTION_RETREAT_3:
            if (FUN_004cfac0(&self->skelAnime, self->animEndFrame, 2.0f / 3)) {
                s32 anim = 61;

                self->subAction = KNIGHT_SUB_ACTION_RETREAT_2;
                if (self->unk_10C4) {
                    anim = 6;
                }
                FUN_00515538(&self->skelAnime, anim, -2.0f);
                self->animEndFrame = 1000.0f;
            }
            goto common_case;

        common_case:
            self->bodyCollider.base.colMaterial = COL_MATERIAL_NONE;
            Math_ApproachZeroF(&self->actor.speed, 1.0f, 1.0f);

            if (self->animEndFrame > 10.0f) {
                Math_ApproachS(&self->actor.world.rot.y, self->yawToPlayer, 2, 0xE00);
            }

            if ((play->sMirRayInstance != NULL) && (play->sMirRayInstance->unk_354 > 0.1f)) {
                self->timers[0] = (Rand_ZeroFloat(15.0f) + 10.0f) * 3.0f * 0.5f + 0.5f;
            }

            self->canRetreat = true;
            break;
    }

    if (self->timers[0] == 0) {
        EnKnight_SetupStrafe(self, play, 0x7000);
    }
}
}
