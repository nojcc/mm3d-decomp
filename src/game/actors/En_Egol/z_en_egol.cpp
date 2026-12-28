/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Egol/z_en_egol.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * EnEgol_Retreat has no footstep impact effects (mm's block spawning EYEGORE_EFFECT_IMPACT on the animation's
 * footstep frames is gone; only the copy of gZeroVec3f into spawnPos is left), and calls EnEgol_FootstepEffects
 * with frames 3.0f and 7.0f (mm's 5.0f and 0.0f); EnEgol_GetWaypoint is static (MM3D inlines it).
 * EnEgol_SetupStop is in z_en_egol_2.cpp (EnEgol_Retreat calls it out of line).
 * EnEgol_StartDeathCutscene clears shape.shadowScale before it sets action and actionFunc (mm: after).
 * EnEgol_SlamWait waits 30 frames (mm's 20) and inlines EnEgol_SetupSlamEnd (static).
 * Animation_OnFrame is FUN_004cfac0(&skelAnime, frame, 2.0f / 3) throughout; Actor_RequestQuakeAndRumble has no rumble
 * in MM3D. In the NON_MATCHING context: EnEgol_Stop does not call EnEgol_FootstepEffects (mm's 28.0f and 13.0f) but
 * plays NA_SE_EN_EYEGOLE_WALK on frames 8, 22, 35 and 39 of animation 16. EnEgol_Slam plays NA_SE_EN_EYEGOLE_WALK on
 * frame 4 (not in mm), spawns its stones with FUN_001f7488(1, 3) (mm's Rand_S16Offset) and its impact effect for 150
 * frames at scale 0.024f (mm's 100 and 0.03f); EnEgol_DestroyBlocks takes its two positions by pointer (mm's by value).
 * EnEgol_Punch plays NA_SE_EN_EYEGOLE_WALK on frame 14 and an MM3D sound (0x1000766) on frame 3 (neither in mm).
 * EnEgol_SpawnEffect's debris timer is mm's 20 + Rand_ZeroFloat(10) frames * 1.5, and an impact effect keeps its rot.y
 * (mm zeroes it). EnEgol_SetupRetreat and EnEgol_SetupSlamWait are static (MM3D inlines them).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 * EnEgol_Destroy also frees the skeleton (0x35598C), four arrays of ten models (0x355990), the model at 0xB74
 * (0x3559E0) and the one at 0xC18, which it clears (0x3559E4). */
#include "game/actors/En_Egol/z_en_egol.h"

extern "C" {

static void EnEgol_GetWaypoint(EnEgol* self) {
    if ((self->pathIndex != PATH_INDEX_NONE) && (self->path != NULL) &&
        !SubS_CopyPointFromPath(self->path, self->waypoint, &self->waypointPos)) {
        Actor_Kill(&self->actor);
    }
}

void EnEgol_Retreat(EnEgol* self, PlayState* play) {
    s16 angleToFacing = self->actor.world.rot.y - self->actor.yawTowardsPlayer;
    Vec3f toWaypoint;
    Vec3f spawnPos;
    Player* player = GET_PLAYER(play);

    if ((ABS_ALT(angleToFacing) < 0x3000) && (fabsf(self->actor.world.pos.y - player->actor.world.pos.y) < 50.0f) &&
        (self->actor.xzDistToPlayer < 100.0f) && (player->invincibilityTimer == 0)) {
        func_800B8D50(play, &self->actor, 2.0f, (s32)Rand_CenteredFloat(0x2000) + self->actor.world.rot.y, 5.0f, 0x10);
    }
    Math_Vec3f_Copy(&spawnPos, &gZeroVec3f);
    Math_ApproachF(&self->actor.world.pos.x, self->waypointPos.x, 0.5f,
                   fabsf(Math_SinS(self->actor.world.rot.y) * 10.0f));
    Math_ApproachF(&self->actor.world.pos.z, self->waypointPos.z, 0.5f,
                   fabsf(Math_CosS(self->actor.world.rot.y) * 10.0f));
    Math_SmoothStepToS(&self->actor.world.rot.y, Math_Vec3f_Yaw(&self->actor.world.pos, &self->waypointPos), 1, 0x7D0,
                       0);
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.world.rot.y + 0x8000, 1, 0x7D0, 0);
    EnEgol_FootstepEffects(self, play, 3.0f, 7.0f);
    toWaypoint.x = self->actor.world.pos.x - self->waypointPos.x;
    toWaypoint.z = self->actor.world.pos.z - self->waypointPos.z;
    if (sqrtf(SQXZ(toWaypoint)) < 4.0f) {
        self->waypoint--;
        if (self->waypoint < 0) {
            self->waypoint = 0;
            EnEgol_SetupStop(self);
        }
        EnEgol_GetWaypoint(self);
    }
}

#define ENESTONE_TYPE_LARGE 0

// An MM3D sound EnEgol_Punch plays on its third frame; the N64 game's id would be 0x3AFE, past its enemy bank.
#define NA_SE_EN_EYEGOLE_PUNCH_MM3D 0x1000766

void EnEgol_FootstepEffects(EnEgol* self, PlayState* play, f32 leftFootFrame, f32 rightFootFrame) {
    if (FUN_004cfac0(&self->skelAnime, leftFootFrame, 2.0f / 3) ||
        FUN_004cfac0(&self->skelAnime, rightFootFrame, 2.0f / 3)) {
        Vec3f spawnPos;
        Player* player = GET_PLAYER(play);
        s32 quakeYOffset;

        Actor_PlaySfx(&self->actor, NA_SE_EN_EYEGOLE_WALK);
        quakeYOffset = 4 - (s32)(fabsf(player->actor.world.pos.y - self->actor.world.pos.y) * 0.02f);
        if (quakeYOffset > 4) {
            quakeYOffset = 4;
        } else if (quakeYOffset < 1) {
            quakeYOffset = 1;
        }

        if (player->stateFlags3 != PLAYER_STATE3_1000000) {
            Actor_RequestQuakeAndRumble(&self->actor, play, quakeYOffset, 2);
        }
        if (FUN_004cfac0(&self->skelAnime, leftFootFrame, 2.0f / 3)) {
            Math_Vec3f_Copy(&spawnPos, &self->leftFootPos);
            CopyF32(&spawnPos.y, &self->actor.floorHeight);
            Actor_SpawnFloorDustRing(play, &self->actor, &spawnPos, 0.0f, 10, 6.0f, 50, 30, true);
        } else {
            Math_Vec3f_Copy(&spawnPos, &self->rightFootPos);
            CopyF32(&spawnPos.y, &self->actor.floorHeight);
            Actor_SpawnFloorDustRing(play, &self->actor, &spawnPos, 0.0f, 10, 6.0f, 50, 30, true);
        }
    }
}

void EnEgol_StartDeathCutscene(EnEgol* self, PlayState* play) {
    if (!CutsceneManager_IsNext(self->actor.csId, 0)) {
        CutsceneManager_Queue(self->actor.csId, 1);
    } else {
        CutsceneManager_StartWithPlayerCs(self->actor.csId, &self->actor);
        self->subCamId = CutsceneManager_GetCurrentSubCamId(self->actor.csId);
        self->subCamFovTarget = 60.0f;
        EnEgol_ChangeAnim(self, EYEGORE_ANIM_DEATH);
        self->actor.shape.shadowScale = 0.0f;
        self->action = EYEGORE_ACTION_DYING;
        self->actionFunc = EnEgol_Death;
    }
}

#ifdef NON_MATCHING
// EnEgol_Stop, with EnEgol_SetupRetreat, which it inlines: 4 words off; the literal pool holds the 2/3 frame step
// FUN_004cfac0 is passed (which the game keeps in s17) before the first frame; the game's holds that frame first.
static void EnEgol_SetupRetreat(EnEgol* self) {
    EnEgol_ChangeAnim(self, EYEGORE_ANIM_RETREAT);
    self->laserCount = 0;
    EnEgol_GetWaypoint(self);
    self->actor.world.rot.y = Math_Vec3f_Yaw(&self->actor.world.pos, &self->waypointPos);
    self->actor.shape.rot.y = self->actor.world.rot.y + 0x8000;
    self->action = EYEGORE_ACTION_RETREAT;
    self->actionFunc = EnEgol_Retreat;
}

void EnEgol_Stop(EnEgol* self, PlayState* play) {
    s32 isHome = false;
    f32 curFrame = FUN_004ab850(&self->skelAnime);
    s16 angleToHome;

    if (self->animIndex == EYEGORE_ANIM_16) {
        if (FUN_004cfac0(&self->skelAnime, 8.0f, 2.0f / 3)) {
            Actor_PlaySfx(&self->actor, NA_SE_EN_EYEGOLE_WALK);
        }
        if (FUN_004cfac0(&self->skelAnime, 22.0f, 2.0f / 3)) {
            Actor_PlaySfx(&self->actor, NA_SE_EN_EYEGOLE_WALK);
        }
        if (FUN_004cfac0(&self->skelAnime, 35.0f, 2.0f / 3)) {
            Actor_PlaySfx(&self->actor, NA_SE_EN_EYEGOLE_WALK);
        }
        if (FUN_004cfac0(&self->skelAnime, 39.0f, 2.0f / 3)) {
            Actor_PlaySfx(&self->actor, NA_SE_EN_EYEGOLE_WALK);
        }
    }
    if (self->isRetreating) {
        Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.home.rot.y, 5, 0xBB8, 5);
        self->actor.world.rot.y = self->actor.shape.rot.y;
        angleToHome = self->actor.world.rot.y - self->actor.home.rot.y;
    }
    if (!self->isRetreating) {
        isHome = true;
    } else if (ABS_ALT(angleToHome) < 0x64) {
        self->actor.world.rot.y = self->actor.shape.rot.y = self->actor.home.rot.y;
        isHome = true;
    }
    if (isHome && (curFrame >= self->animEndFrame)) {
        self->isRetreating ^= true;
        if (!self->isRetreating) {
            EnEgol_ChangeAnim(self, EYEGORE_ANIM_SIT);
            Actor_PlaySfx(&self->actor, NA_SE_EN_EYEGOLE_SIT);
            self->laserCount = 0;
            self->actionFunc = EnEgol_Wait;
        } else {
            EnEgol_SetupRetreat(self);
        }
    }
}
#endif

#ifdef NON_MATCHING
// 6 words off: the game copies pos through r1, armcc through r0.
void EnEgol_SpawnEffect(EnEgol* self, Vec3f* pos, Vec3s* rot, s16 lifetime, f32 scale, s16 type) {
    EnEgolEffect* effect = self->effects;
    s16 i;

    for (i = 0; i < ARRAY_COUNT(self->effects); i++, effect++) {
        if (!effect->isActive) {
            effect->isActive = true;
            effect->scale = scale;
            CopyF32(&effect->pos.x, &pos->x);
            CopyF32(&effect->pos.y, &pos->y);
            CopyF32(&effect->pos.z, &pos->z);
            effect->timer = lifetime;
            effect->alpha = 255;
            effect->type = type;
            effect->rot.x = Rand_CenteredFloat(0x7530);
            effect->rot.y = Rand_CenteredFloat(0x7530);
            effect->rot.z = Rand_CenteredFloat(0x7530);
            if ((effect->type == EYEGORE_EFFECT_PIECE_LARGE) || (effect->type == EYEGORE_EFFECT_PIECE_SMALL)) {
                effect->accel.y = -1.0f;
                effect->velocity.x = 4.0f * (Rand_ZeroOne() - 0.5f);
                effect->velocity.y = 10.0f + (10.0f * Rand_ZeroOne());
                effect->velocity.z = 4.0f * (Rand_ZeroOne() - 0.5f);
                break;
            } else if (effect->type == EYEGORE_EFFECT_DEBRIS) {
                effect->accel.y = -1.0f;
                effect->velocity.x = 0.5f * (Rand_ZeroOne() - 0.5f);
                effect->velocity.y = 5.0f + (5.0f * Rand_ZeroOne());
                effect->velocity.z = 0.5f * (Rand_ZeroOne() - 0.5f);
                effect->timer = (20.0f + Rand_ZeroFloat(10.0f)) * 3.0f * 0.5f;
                break;
            } else if (effect->type == EYEGORE_EFFECT_IMPACT) {
                effect->rot.x = rot->x;
                effect->rot.z = rot->z;
                break;
            }
        }
    }
}
#endif

#ifdef NON_MATCHING
// EnEgol_Slam, with EnEgol_SetupSlamWait, which it inlines: 27 words off; the literal pool holds the 2/3 frame step
// FUN_004cfac0 is passed (which the game keeps in s17) before the first frame; the game's holds that frame first, and
// armcc tests 10.0f <= curFrame <= 17.0f as one range (a subtract and an unsigned compare) where the game compares
// with 17.0f, then 10.0f.
static void EnEgol_SetupSlamWait(EnEgol* self) {
    EnEgol_ChangeAnim(self, EYEGORE_ANIM_SLAM_WAIT);
    self->actionTimer = 0;
    self->eyeCollider.elements[0].base.elemMaterial = ELEM_MATERIAL_UNK1;
    self->action = EYEGORE_ACTION_SLAM_WAIT;
    self->actionFunc = EnEgol_SlamWait;
}

void EnEgol_Slam(EnEgol* self, PlayState* play) {
    f32 curFrame = FUN_004ab850(&self->skelAnime);

    Math_SmoothStepToS(&self->headRot, 0, 1, 0x3E8, 0);
    if (FUN_004cfac0(&self->skelAnime, 4.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_EYEGOLE_WALK);
    }
    if (FUN_004cfac0(&self->skelAnime, 17.0f, 2.0f / 3)) {
        s32 i;
        s32 spawnCount;
        Player* player = GET_PLAYER(play);
        Vec3f spawnPos;
        f32 dyToPlayer = fabsf(player->actor.world.pos.y - self->actor.world.pos.y);
        s32 quakeYOffset;

        Actor_PlaySfx(&self->actor, NA_SE_EV_EXPLOSION);
        quakeYOffset = 4 - (s32)(dyToPlayer * 0.02f);
        if (quakeYOffset > 4) {
            quakeYOffset = 4;
        } else if (quakeYOffset < 1) {
            quakeYOffset = 1;
        }
        Actor_RequestQuakeAndRumble(&self->actor, play, quakeYOffset, 2);
        if (self->actor.floorBgId == BGCHECK_SCENE) {
            Math_Vec3f_Copy(&spawnPos, &self->actor.world.pos);
            spawnPos.x += Math_SinS(self->actor.world.rot.y) * 60.0f;
            CopyF32(&spawnPos.y, &self->actor.floorHeight);
            spawnPos.z += Math_CosS(self->actor.world.rot.y) * 60.0f;
            spawnCount = FUN_001f7488(1, 3);
            for (i = 0; i < spawnCount; i++) {
                Actor_Spawn(&play->actorCtx, play, ACTOR_EN_ESTONE, spawnPos.x, spawnPos.y, spawnPos.z, 0,
                            self->actor.world.rot.y, 0, ENESTONE_TYPE_LARGE, 1);
            }
            Actor_SpawnFloorDustRing(play, &self->actor, &spawnPos, 30.0f, 30, 10.0f, 100, 30, true);
            Math_Vec3f_Copy(&spawnPos, &self->actor.world.pos);
            spawnPos.x += Math_SinS(self->actor.world.rot.y) * 55.0f;
            spawnPos.y = self->actor.floorHeight + 2.0f;
            spawnPos.z += Math_CosS(self->actor.world.rot.y) * 55.0f;
            EnEgol_SpawnEffect(self, &spawnPos, &gZeroVec3s, 150, 0.024f, EYEGORE_EFFECT_IMPACT);
        }
        EnEgol_DestroyBlocks(self, play, &self->rightHandPos, &self->leftHandPos);
    }
    if (curFrame >= self->animEndFrame) {
        EnEgol_SetupSlamWait(self);
    } else if ((self->skelAnime.unk_3C.curFrame <= 17.0f) && (self->skelAnime.unk_3C.curFrame >= 10.0f)) {
        CollisionCheck_SetAT(play, &play->colChkCtx, &self->bodyCollider.base);
    }
}
#endif

#ifdef NON_MATCHING
// 4 words off; the literal pool holds the 2/3 frame step FUN_004cfac0 is passed (which the game keeps in s17) before
// the first frame; the game's holds that frame first.
void EnEgol_Punch(EnEgol* self, PlayState* play) {
    f32 curFrame = FUN_004ab850(&self->skelAnime);

    Math_SmoothStepToS(&self->headRot, 0, 1, 0x3E8, 0);
    if (FUN_004cfac0(&self->skelAnime, 14.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_EYEGOLE_WALK);
    }
    if (FUN_004cfac0(&self->skelAnime, 3.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_EYEGOLE_PUNCH_MM3D);
    }
    if (curFrame >= self->animEndFrame) {
        self->bodyCollider.elements[0].dim.modelSphere.radius = 20;
        self->bodyCollider.elements[1].dim.modelSphere.radius = 20;
        EnEgol_SetupWalk(self);
    } else if (!self->hitPlayer) {
        if ((self->bodyCollider.elements[0].base.atElemFlags & ATELEM_HIT) ||
            (self->bodyCollider.elements[1].base.atElemFlags & ATELEM_HIT)) {
            self->hitPlayer = true;
            func_800B8D50(play, &self->actor, 10.0f, self->actor.home.rot.y, 10.0f, 0);
        }
        if (!(self->bodyCollider.base.atFlags & AT_BOUNCED)) {
            CollisionCheck_SetAT(play, &play->colChkCtx, &self->bodyCollider.base);
        }
    }
}
#endif

static void EnEgol_SetupSlamEnd(EnEgol* self) {
    EnEgol_ChangeAnim(self, EYEGORE_ANIM_SLAM_END);
    self->actionTimer = 0;
    self->action = EYEGORE_ACTION_SLAM_END;
    self->actionFunc = EnEgol_SlamEnd;
}

void EnEgol_SlamWait(EnEgol* self, PlayState* play) {
    f32 curFrame = FUN_004ab850(&self->skelAnime);

    if (curFrame >= self->animEndFrame) {
        self->actionTimer++;
        if (self->actionTimer > 30) {
            self->eyeCollider.elements[0].base.elemMaterial = ELEM_MATERIAL_UNK2;
            EnEgol_SetupSlamEnd(self);
        }
    }
}

void EnEgol_Destroy(Actor* thisx, PlayState* play) {
    EnEgol* self = (EnEgol*)thisx;

    Collider_DestroyJntSph(play, &self->bodyCollider);
    Collider_DestroyJntSph(play, &self->eyeCollider);
    Collider_DestroyQuad(play, &self->laserCollider);
    FUN_001fd148(&self->skelAnime);
    FUN_004ff040(self, 10, self->unk_B78);
    FUN_004ff040(self, 10, self->unk_BA0);
    FUN_004ff040(self, 10, self->unk_BC8);
    FUN_004ff040(self, 10, self->unk_BF0);
    func_0048E654(&self->unk_B74);
    if (self->unk_C18 != NULL) {
        FUN_0020b8b8(FUN_001f1398(), self->unk_C18);
        self->unk_C18 = NULL;
    }
}
}
