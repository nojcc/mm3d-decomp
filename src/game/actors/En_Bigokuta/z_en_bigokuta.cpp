/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bigokuta/z_en_bigokuta.c.
 * Function bodies follow mm but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's (Grezzo's) edits:
 * - MM3D runs at 30 frames a second: EnBigokuta_SuckInPlayer counts to 14 (mm's 9), EnBigokuta_SetupHoldPlayer sets
 *   18 (12), EnBigokuta_HoldPlayer ends at -36 (-24), EnBigokuta_PlayDeathCutscene waits 5 (3),
 *   EnBigokuta_SetupDeathEffects sets 15 (10), EnBigokuta_PlayDeathEffects puffs at 9 (6) and sinks 0.13333334f a
 *   frame (0.2f), EnBigokuta_SetupSuckInPlayer starts at frame 19 (12), and ripples come every 11 frames (7).
 * - Distances: the player is held and the camera aims 99 units out (mm's 66); the shell cylinder's radius is 120 (75).
 * - The skeleton and animations are handles (this file's data), the skeleton set up in EnBigokuta_Init's
 *   not-killed branch through FUN_004e7848, which also sets unk_020's bit 3 and skelAnime.unk_88; EnBigokuta_Destroy
 * frees it. MM3D's skeleton has 19 limbs in another order (sLimbToBodyParts).
 * - EnBigokuta_IdleAboveWater tests the line of sight from 40 units above the Big Octo to 40 above the player
 *   (BgCheck_EntityLineTest1) before the grab. The game loads that 40 before the
 *   copies. play->grabPlayer takes a third argument (0), and FUN_004d06c0 follows a
 *   successful grab and each frame of EnBigokuta_SuckInPlayer; CutsceneManager_Queue and CutsceneManager_IsNext take
 *   MM3D's second argument.
 * - EnBigokuta_ShootPlayer sets the player's actionVar2 to 151 (mm's 100).
 * - EnBigokuta_PlayDeathCutscene no longer sets colorFilterTimer; EnBigokuta_CheckOneHitKill's color filter is 160
 *   for 21 frames (mm's 255 for the death animation's length), and after an arrow hit it calls FUN_00512adc and sets
 *   the actor's unk_1D7 to 1; EnBigokuta_Update sets unk_1D7 to 2 each frame. Actor_Spawn takes MM3D's extra argument.
 * - EnBigokuta_PostLimbDraw takes MM3D's matrix (MtxF, 3x4) and reads it directly (mm's Matrix_MultVecX and
 *   Matrix_MultZero), with FUN_00224540 for mm's Matrix_MultVec3f.
 * - EnBigokuta_ValidatePictograph is FUN_00260c28 (its code shape is shared, so it keeps its address name).
 * EnBigokuta_OverrideLimbDraw (0x3B6230) and EnBigokuta_Draw (0x4780DC) are not here: MM3D draws through material
 * calls not yet named (0x2C0DD8, 0x1B6538, 0x1E4A8C, 0x43F288). The profile (0x670FD0) is not ported, as no unit
 * defines profiles.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/En_Bigokuta/z_en_bigokuta.h"

extern "C" {

void* gBigOctoSkel = (void*)0;
struct AnimationHeader* gBigOctoRiseOutOfWaterAnim = (struct AnimationHeader*)0;
struct AnimationHeader* gBigOctoDeathAnim = (struct AnimationHeader*)1;
struct AnimationHeader* gBigOctoIdleAnim = (struct AnimationHeader*)3;

static ColliderCylinderInit sShellCylinderInit = {
    {
        COL_MATERIAL_HARD,
        AT_NONE,
        AC_ON | AC_HARD | AC_TYPE_PLAYER,
        OC1_ON | OC1_TYPE_ALL,
        OC2_TYPE_1,
        COLSHAPE_CYLINDER,
    },
    {
        ELEM_MATERIAL_UNK0,
        { 0x00000000, 0x00, 0x00 },
        { 0xF7CFC74F, 0x00, 0x00 },
        ATELEM_NONE | ATELEM_SFX_NORMAL,
        ACELEM_ON,
        OCELEM_ON,
    },
    { 120, 125, 0, { 0, 0, 0 } },
};

static ColliderCylinderInit sBodyCylinderInit = {
    {
        COL_MATERIAL_HIT0,
        AT_NONE,
        AC_ON | AC_TYPE_PLAYER,
        OC1_NONE,
        OC2_TYPE_1,
        COLSHAPE_CYLINDER,
    },
    {
        ELEM_MATERIAL_UNK0,
        { 0x00000000, 0x00, 0x00 },
        { 0x000038B0, 0x00, 0x00 },
        ATELEM_NONE | ATELEM_SFX_NORMAL,
        ACELEM_ON,
        OCELEM_NONE,
    },
    { 70, 125, 0, { 0, 0, 0 } },
};

static CollisionCheckInfoInit sColChkInfoInit = { 4, 130, 120, MASS_HEAVY };

static InitChainEntry sInitChain[] = {
    ICHAIN_F32(cullingVolumeDistance, 2500, ICHAIN_CONTINUE),
    ICHAIN_F32(lockOnArrowOffset, 2000, ICHAIN_CONTINUE),
    ICHAIN_U8(attentionRangeType, ATTENTION_RANGE_2, ICHAIN_CONTINUE),
    ICHAIN_S8(hintId, TATL_HINT_ID_BIG_OCTO, ICHAIN_CONTINUE),
    ICHAIN_VEC3F_DIV1000(scale, 33, ICHAIN_STOP),
};

#ifdef NON_MATCHING
// 9 words off: the game ors unk_020's bit 3 and copies self for the inlined EnBigokuta_SetupIdle before it stores
// skelAnime.unk_88; armcc stores skelAnime.unk_88 first and copies self later.
void EnBigokuta_Init(Actor* thisx, PlayState* play) {
    EnBigokuta* self = (EnBigokuta*)thisx;

    Actor_ProcessInitChain(&self->actor, sInitChain);
    Collider_InitAndSetCylinder(play, &self->shellCollider, &self->actor, &sShellCylinderInit);
    Collider_InitAndSetCylinder(play, &self->bodyCollider, &self->actor, &sBodyCylinderInit);
    CollisionCheck_SetInfo(&self->actor.colChkInfo, NULL, &sColChkInfoInit);
    self->csId = CutsceneManager_GetAdditionalCsId(self->actor.csId);

    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_CLEARED_WOODFALL_TEMPLE) ||
        ((EN_BIGOKUTA_GET_SWITCH_FLAG(&self->actor) != 0xFF) &&
         Flags_GetSwitch(play, EN_BIGOKUTA_GET_SWITCH_FLAG(&self->actor)))) {
        Actor_Kill(&self->actor);
    } else {
        FUN_004e7848(&self->actor, play, &self->skelAnime, gBigOctoSkel, gBigOctoIdleAnim, self->jointTable,
                     self->morphTable, BIGOKUTA_LIMB_MAX);
        self->actor.unk_020[0] |= 8;
        self->skelAnime.unk_88 = 2;
        self->actor.world.pos.y -= 99.0f;
        EnBigokuta_SetupIdle((EnBigokuta*)thisx);
    }

    self->subCamAt.x = (Math_SinS(self->actor.home.rot.y) * 99.0f) + self->actor.world.pos.x;
    self->subCamAt.y = (self->actor.home.pos.y - 49.5f) + 42.899998f;
    self->subCamAt.z = (Math_CosS(self->actor.home.rot.y) * 99.0f) + self->actor.world.pos.z;

    self->validationFunc = FUN_00260c28;
}
#endif

void EnBigokuta_Destroy(Actor* thisx, PlayState* play) {
    EnBigokuta* self = (EnBigokuta*)thisx;

    Collider_DestroyCylinder(play, &self->shellCollider);
    Collider_DestroyCylinder(play, &self->bodyCollider);
    FUN_001fd148(&self->skelAnime);
}

static void EnBigokuta_SetupCutsceneCamera(EnBigokuta* self, PlayState* play, Vec3f* subCamAt, Vec3f* subCamEye) {
    s16 angle;

    CutsceneManager_Start(self->actor.csId, &self->actor);
    self->subCamId = CutsceneManager_GetCurrentSubCamId(self->actor.csId);
    Play_SetCameraAtEye(play, self->subCamId, subCamAt, subCamEye);

    angle = BINANG_SUB(FUN_004e81c4(&self->actor, subCamEye), self->actor.home.rot.y);
    if (angle > 0) {
        angle = BINANG_ADD(self->actor.home.rot.y, 0x1800);
    } else {
        angle = BINANG_SUB(self->actor.home.rot.y, 0x1800);
    }

    self->subCamEye.x = (Math_SinS(angle) * 250.0f) + self->subCamAt.x;
    self->subCamEye.y = self->subCamAt.y + 100.0f;
    self->subCamEye.z = (Math_CosS(angle) * 250.0f) + self->subCamAt.z;
}

static void EnBigokuta_MoveCamera(EnBigokuta* self, PlayState* play) {
    Camera* subCam = Play_GetCamera(play, self->subCamId);

    Math_Vec3f_StepTo(&subCam->eye, &self->subCamEye, 20.0f);
    Math_Vec3f_StepTo(&subCam->at, &self->subCamAt, 20.0f);
    Play_SetCameraAtEye(play, self->subCamId, &subCam->at, &subCam->eye);
}

static void EnBigokuta_ResetCamera(EnBigokuta* self, PlayState* play) {
    Camera* subCam;

    if (self->subCamId != SUB_CAM_ID_DONE) {
        subCam = Play_GetCamera(play, self->subCamId);
        Play_SetCameraAtEye(play, CAM_ID_MAIN, &subCam->at, &subCam->eye);
        self->subCamId = SUB_CAM_ID_DONE;
        CutsceneManager_Stop(self->actor.csId);
    }
}

static void EnBigokuta_ShootPlayer(EnBigokuta* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (&self->actor == player->actor.parent) {
        player->actor.parent = NULL;
        player->av2.actionVar2 = 151;
        player->actor.velocity.y = 0.0f;
        player->actor.world.pos.x += 20.0f * Math_SinS(self->actor.home.rot.y);
        player->actor.world.pos.z += 20.0f * Math_CosS(self->actor.home.rot.y);
        func_800B8D50(play, &self->actor, 10.0f, self->actor.home.rot.y, 10.0f, 4);
    }
    EnBigokuta_ResetCamera(self, play);
}

s32 FUN_00260c28(PlayState* play, Actor* thisx) {
    return Snap_ValidatePictograph(play, thisx, PICTO_VALID_BIG_OCTO, &thisx->focus.pos, &thisx->shape.rot, 280.0f,
                                   1800.0f, -1);
}

static s32 EnBigokuta_IsInWater(EnBigokuta* self, PlayState* play) {
    WaterBox* waterBox;
    s32 bgId;

    self->actor.floorHeight =
        BgCheck_EntityRaycastFloor5(&play->colCtx, &self->actor.floorPoly, &bgId, &self->actor, &self->actor.world.pos);
    if (!BgCheck_GetWaterSurfaceNoBgId(play, &play->colCtx, self->actor.world.pos.x, self->actor.world.pos.z,
                                       &self->actor.home.pos.y, &waterBox) ||
        (self->actor.home.pos.y <= self->actor.floorHeight)) {
        return false;
    } else {
        return true;
    }
}

static void EnBigokuta_SpawnRipple(EnBigokuta* self, PlayState* play) {
    Vec3f ripplePos;

    CopyF32(&ripplePos.x, &self->actor.world.pos.x);
    ripplePos.y = self->actor.home.pos.y;
    CopyF32(&ripplePos.z, &self->actor.world.pos.z);
    EffectSsGRipple_Spawn(play, &ripplePos, 1000, 1400, 0);
}

void EnBigokuta_SetupIdle(EnBigokuta* self) {
    FUN_0048e844(&self->skelAnime, &gBigOctoIdleAnim, 0.5f, 0.0f, 0.0f, ANIMMODE_LOOP_INTERP, -3.0f);
    self->actionFunc = EnBigokuta_Idle;
}

static void EnBigokuta_SetupRise(EnBigokuta* self, PlayState* play) {
    Vec3f splashPos;
    s32 i;
    s16 angle = 0;

    Animation_PlayOnce(&self->skelAnime, &gBigOctoRiseOutOfWaterAnim);
    CopyF32(&splashPos.y, &self->actor.home.pos.y);
    for (i = 0; i < 8; i++) {
        splashPos.x = Math_SinS(angle) * 70.0f + self->actor.world.pos.x;
        splashPos.z = Math_CosS(angle) * 70.0f + self->actor.world.pos.z;
        EffectSsGSplash_Spawn(play, &splashPos, NULL, NULL, 0, Rand_S16Offset(1000, 200));
        angle = BINANG_ADD(angle, 0x2000);
    }
    Actor_PlaySfx(&self->actor, NA_SE_EN_DAIOCTA_LAND);
    self->actionFunc = EnBigokuta_RiseOutOfWater;
}

void EnBigokuta_Idle(EnBigokuta* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    FUN_004cfab0(&self->skelAnime);
    Math_StepToF(&self->actor.world.pos.y, self->actor.home.pos.y - 99.0f, 2.5f);
    Math_ApproachS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 5, 0x1000);
    if ((self->actor.xzDistToPlayer < 300.0f) && ((player->actor.world.pos.y - self->actor.home.pos.y) < 100.0f)) {
        EnBigokuta_SetupRise(self, play);
    }
}

void EnBigokuta_RiseOutOfWater(EnBigokuta* self, PlayState* play) {
    Math_StepToF(&self->actor.world.pos.y, self->actor.home.pos.y - 16.5f, 15.0f);
    if (FUN_004cfab0(&self->skelAnime)) {
        EnBigokuta_SetupIdleAboveWater(self);
    }
}

void EnBigokuta_SetupIdleAboveWater(EnBigokuta* self) {
    FUN_005153c0(&self->skelAnime, &gBigOctoIdleAnim, -5.0f);
    self->actionFunc = EnBigokuta_IdleAboveWater;
}

static void EnBigokuta_SetupSuckInPlayer(EnBigokuta* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    player->actor.parent = &self->actor;
    self->actor.shape.rot.y = self->actor.yawTowardsPlayer;
    Math_Vec3f_Copy(&self->playerPos, &player->actor.world.pos);
    self->timer = 0;

    FUN_0048e844(&self->skelAnime, &gBigOctoIdleAnim, 1.0f, 19.0f, 19.0f, ANIMMODE_ONCE, -3.0f);
    CutsceneManager_Queue(self->actor.csId, 1);

    self->playerHoldPos.x = (Math_SinS(self->actor.shape.rot.y) * 99.0f) + self->actor.world.pos.x;
    self->playerHoldPos.y = (self->actor.home.pos.y - 49.5f) + 42.899998f;
    self->playerHoldPos.z = (Math_CosS(self->actor.shape.rot.y) * 99.0f) + self->actor.world.pos.z;

    Actor_PlaySfx(&self->actor, NA_SE_EN_SLIME_DEAD);
    self->actionFunc = EnBigokuta_SuckInPlayer;
}

#ifdef NON_MATCHING
// 4 words off. It matches with the 40.0f held in a local, which is steering (CONTRIBUTING section 6).
void EnBigokuta_IdleAboveWater(EnBigokuta* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    Math_StepToF(&self->actor.world.pos.y, self->actor.home.pos.y - 16.5f, 2.5f);
    Math_ApproachS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 5, 0x1000);

    if ((self->actor.xzDistToPlayer > 400.0f) || (self->actor.playerHeightRel > 200.0f)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_DAIOCTA_SINK);
        EnBigokuta_SetupIdle(self);
    } else if (self->actor.xzDistToPlayer < 200.0f) {
        Player* player = GET_PLAYER(play);
        Vec3f posA;
        Vec3f posB;
        Vec3f posResult;
        CollisionPoly* poly;
        s32 bgId;
        // The same 40 is added to both ends of the line test, so it is loaded before the copies.

        Math_Vec3f_Copy(&posA, &self->actor.world.pos);
        posA.y += 40.0f;
        Math_Vec3f_Copy(&posB, &player->actor.world.pos);
        posB.y += 40.0f;
        if (!BgCheck_EntityLineTest1(&play->colCtx, &posA, &posB, &posResult, &poly, true, false, false, true, &bgId) &&
            play->grabPlayer(play, GET_PLAYER(play), 0)) {
            FUN_004d06c0(play);
            EnBigokuta_SetupSuckInPlayer(self, play);
        }
    }
}
#endif

void EnBigokuta_UpdateOrSetupCam(EnBigokuta* self, PlayState* play) {
    if (self->actor.csId != CS_ID_NONE) {
        if (self->subCamId != SUB_CAM_ID_DONE) {
            EnBigokuta_MoveCamera(self, play);
        } else if (CutsceneManager_IsNext(self->actor.csId, 0)) {
            Camera* mainCam = Play_GetCamera(play, CAM_ID_MAIN);

            EnBigokuta_SetupCutsceneCamera(self, play, &mainCam->at, &mainCam->eye);
        } else {
            CutsceneManager_Queue(self->actor.csId, 1);
        }
    }
}

static void EnBigokuta_SetupHoldPlayer(EnBigokuta* self) {
    self->timer = 18;
    self->actionFunc = EnBigokuta_HoldPlayer;
}

void EnBigokuta_SuckInPlayer(EnBigokuta* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    EnBigokuta_UpdateOrSetupCam(self, play);
    FUN_004cfab0(&self->skelAnime);
    Math_StepToF(&self->actor.world.pos.y, self->actor.home.pos.y - 49.5f, 10.0f);
    FUN_004d06c0(play);

    if (self->timer < 14) {
        self->timer++;
    }

    player->av2.actionVar2 = 0;
    Math_Vec3f_Copy(&player->actor.world.pos, &self->playerPos);
    if (Math_Vec3f_StepTo(&player->actor.world.pos, &self->playerHoldPos, sqrtf(self->timer) * 5.0f) < 0.1f) {
        s16 rotY = self->actor.shape.rot.y;

        if (Math_ScaledStepToS(&self->actor.shape.rot.y, self->actor.home.rot.y, 0x800)) {
            EnBigokuta_SetupHoldPlayer(self);
        }

        self->playerHoldPos.x = (Math_SinS(self->actor.shape.rot.y) * 99.0f) + self->actor.world.pos.x;
        self->playerHoldPos.y = (self->actor.home.pos.y - 49.5f) + 42.899998f;
        self->playerHoldPos.z = (Math_CosS(self->actor.shape.rot.y) * 99.0f) + self->actor.world.pos.z;

        Math_Vec3f_Copy(&player->actor.world.pos, &self->playerHoldPos);
        Math_Vec3f_Copy(&self->playerPos, &player->actor.world.pos);
        player->actor.shape.rot.y += BINANG_SUB(self->actor.shape.rot.y, rotY);
    } else {
        Math_Vec3f_Copy(&self->playerPos, &player->actor.world.pos);
        player->actor.velocity.y = 0.0f;
    }
}

void EnBigokuta_HoldPlayer(EnBigokuta* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    self->timer--;
    if (self->timer >= 0) {
        EnBigokuta_UpdateOrSetupCam(self, play);
        Math_Vec3f_Copy(&player->actor.world.pos, &self->playerHoldPos);

        if (self->timer == 0) {
            EnBigokuta_ShootPlayer(self, play);
            Actor_PlaySfx(&self->actor, NA_SE_EN_DAIOCTA_REVERSE);
        }
    } else if (self->timer == -36) {
        EnBigokuta_SetupIdleAboveWater(self);
    }
}

static void EnBigokuta_SetupDeathCutscene(EnBigokuta* self) {
    CutsceneManager_Queue(self->csId, 1);
    self->timer = 0;
    self->bodyCollider.base.acFlags &= ~AC_ON;
    self->actionFunc = EnBigokuta_PlayDeathCutscene;
}

static void EnBigokuta_SetupDeathEffects(EnBigokuta* self) {
    Animation_MorphToPlayOnce(&self->skelAnime, &gBigOctoDeathAnim, -5.0f);
    Actor_PlaySfx(&self->actor, NA_SE_EN_DAIOCTA_DEAD2);
    self->actor.flags &= ~1;
    self->timer = 15;
    self->actionFunc = EnBigokuta_PlayDeathEffects;
}

void EnBigokuta_PlayDeathCutscene(EnBigokuta* self, PlayState* play) {
    Player* player;

    if (self->timer != 0) {
        self->timer--;
        if (self->timer == 0) {
            self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FIRE;
            self->drawDmgEffAlpha = 0.0f;
            Actor_SpawnIceEffects(play, &self->actor, self->bodyPartsPos, BIGOKUTA_BODYPART_MAX, 2, 0.5f, 0.35f);
            EnBigokuta_SetupDeathEffects(self);
        }
    } else if (CutsceneManager_IsNext(self->csId, 0)) {
        CutsceneManager_Start(self->csId, &self->actor);

        if (!CHECK_EVENTINF(EVENTINF_41) && !CHECK_EVENTINF(EVENTINF_35)) {
            Player_SetCsAction(play, &self->actor, PLAYER_CSACTION_WAIT);
        } else {
            player = GET_PLAYER(play);
            player->stateFlags1 |= PLAYER_STATE1_20;
        }

        if (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX) {
            self->timer = 5;
        } else {
            EnBigokuta_SetupDeathEffects(self);
        }
    } else {
        CutsceneManager_Queue(self->csId, 1);
    }
}

#ifdef NON_MATCHING
// 22 words off: the game copies dustPos.x and .z through core registers (CopyF32) and keeps play in r6, the
// colors in r7 and self + 0xA00 in r8; with CopyF32 there armcc swaps those registers (35 off), without it (here)
// it loads the two with vldr and orders the stores to the stack differently.
void EnBigokuta_PlayDeathEffects(EnBigokuta* self, PlayState* play) {
    static Vec3fCtor D_80AC45A4(0.0f, -0.5f, 0.0f);
    static Color_RGBA8 D_80AC45B0 = { 255, 255, 255, 255 };
    static Color_RGBA8 D_80AC45B4 = { 100, 255, 255, 255 };
    static Color_RGBA8 D_80AC45B8 = { 150, 150, 150, 0 };

    if (FUN_004cfab0(&self->skelAnime)) {
        self->actor.world.pos.y -= 0.13333334f;

        if (self->timer > 0) {
            self->timer--;

            if (self->timer == 9) {
                Vec3f dustPos;

                dustPos.x = self->actor.world.pos.x;
                dustPos.y = self->actor.world.pos.y + 150.0f;
                dustPos.z = self->actor.world.pos.z;

                func_800B0DE0(play, &dustPos, &gZeroVec3f, &gZeroVec3f, &D_80AC45B0, &D_80AC45B4, 1200, 20);
                Actor_PlaySfx(&self->actor, NA_SE_EN_OCTAROCK_DEAD2);
            }
        } else {
            self->actor.world.pos.y -= 0.13333334f;

            if (Math_StepToF(&self->actor.scale.y, 0.001f, 0.001f)) {
                s32 i;
                Vec3f bubbleVel;
                Vec3f bubblePos;

                SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 50, NA_SE_EN_COMMON_WATER_MID);
                CopyF32(&bubblePos.y, &self->actor.world.pos.y);

                for (i = 0; i < 20; i++) {
                    bubbleVel.x = Rand_CenteredFloat(10.0f);
                    bubbleVel.y = Rand_ZeroFloat(5.5f) + 5.5f;
                    bubbleVel.z = Rand_CenteredFloat(10.0f);
                    bubblePos.x = self->actor.world.pos.x + (2.0f * bubbleVel.x);
                    bubblePos.z = self->actor.world.pos.z + (2.0f * bubbleVel.z);

                    EffectSsDtBubble_SpawnCustomColor(play, &bubblePos, &bubbleVel, &D_80AC45A4, &D_80AC45B0,
                                                      &D_80AC45B8, Rand_S16Offset(150, 50), 25, false);
                }

                if (EN_BIGOKUTA_GET_SWITCH_FLAG(&self->actor) != 0xFF) {
                    Flags_SetSwitch(play, EN_BIGOKUTA_GET_SWITCH_FLAG(&self->actor));
                }

                CutsceneManager_Stop(self->csId);
                Actor_Kill(&self->actor);

                if (!CHECK_EVENTINF(EVENTINF_41) && !CHECK_EVENTINF(EVENTINF_35)) {
                    Player_SetCsAction(play, &self->actor, PLAYER_CSACTION_END);
                } else {
                    Player* player = GET_PLAYER(play);

                    player->stateFlags1 &= ~PLAYER_STATE1_20;
                }
            }

            if (self->drawDmgEffAlpha > 0.0f) {
                self->drawDmgEffAlpha = self->actor.scale.y * 30.30303f;
            }
        }
    } else {
        Math_StepToF(&self->actor.world.pos.y, self->actor.home.pos.y - 16.5f, 15.0f);
    }
}
#endif

static s32 EnBigokuta_IsNearSwampBoat(EnBigokuta* self, PlayState* play) {
    self->actor.child = SubS_FindActor(play, NULL, ACTORCAT_BG, ACTOR_BG_INGATE);

    if ((self->actor.child != NULL) && (Actor_WorldDistXZToActor(&self->actor, self->actor.child) < 250.0f)) {
        return true;
    } else {
        return false;
    }
}

static void EnBigokuta_CheckOneHitKill(EnBigokuta* self, PlayState* play) {
    if ((self->bodyCollider.base.acFlags & AC_ON) &&
        ((self->bodyCollider.base.acFlags & AC_HIT) ||
         ((play->sceneNum == SCENE_20SICHITAI || play->sceneNum == SCENE_20SICHITAI2) &&
          EnBigokuta_IsNearSwampBoat(self, play)))) {
        Enemy_StartFinishingBlow(play, &self->actor);

        if (self->bodyCollider.base.acFlags & AC_HIT) {
            if (self->bodyCollider.elem.acHitElem->atDmgInfo.dmgFlags & 0x1000) { // Ice Arrow
                self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX;
                self->drawDmgEffScale = 1.2f;
                self->drawDmgEffFrozenSteamScale = 1800.0f * 0.001f;
                self->drawDmgEffAlpha = 1.0f;
            } else if (self->bodyCollider.elem.acHitElem->atDmgInfo.dmgFlags & 0x2000) { // Light Arrow
                self->drawDmgEffType = ACTOR_DRAW_DMGEFF_LIGHT_ORBS;
                self->drawDmgEffScale = 1.2f;
                self->drawDmgEffAlpha = 4.0f;
                Actor_Spawn(&play->actorCtx, play, ACTOR_EN_CLEAR_TAG, self->bodyCollider.elem.acDmgInfo.hitPos.x,
                            self->bodyCollider.elem.acDmgInfo.hitPos.y, self->bodyCollider.elem.acDmgInfo.hitPos.z, 0,
                            0, 0, CLEAR_TAG_PARAMS(CLEAR_TAG_LARGE_LIGHT_RAYS), 1);
            }
            FUN_00512adc(play, &self->bodyCollider.elem, 0);
            self->actor.unk_1D7 = 1;
        }

        self->bodyCollider.base.acFlags &= ~AC_HIT;
        Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_RED, 160, COLORFILTER_BUFFLAG_OPA, 21);
        EnBigokuta_ShootPlayer(self, play);
        EnBigokuta_SetupDeathCutscene(self);
    }
}

#ifdef NON_MATCHING
// 51 words off: the game keeps two copies of self (r4 for the inlined helpers, r7 for the rest) and spills play to
// the stack (push {r0, r1}); armcc keeps one, so every register after differs.
void EnBigokuta_Update(Actor* thisx, PlayState* play) {
    EnBigokuta* self = (EnBigokuta*)thisx;

    if (!EnBigokuta_IsInWater(self, play)) {
        Actor_Kill(&self->actor);
        return;
    }

    if (play->gameplayFrames % 11 == 0) {
        EnBigokuta_SpawnRipple(self, play);
    }

    self->actor.unk_1D7 = 2;
    EnBigokuta_CheckOneHitKill(self, play);
    self->actionFunc(self, play);

    if ((self->bodyCollider.base.acFlags & AC_ON)) {
        self->shellCollider.dim.pos.x = Math_SinS(self->actor.shape.rot.y) * -20.0f + self->actor.world.pos.x;
        CopyF32(&self->shellCollider.dim.pos.y, &self->actor.world.pos.y);
        self->shellCollider.dim.pos.z = Math_CosS(self->actor.shape.rot.y) * -20.0f + self->actor.world.pos.z;

        CopyF32(&self->bodyCollider.dim.pos.x, &self->shellCollider.dim.pos.x);
        CopyF32(&self->bodyCollider.dim.pos.y, &self->shellCollider.dim.pos.y);
        self->bodyCollider.dim.pos.z = self->shellCollider.dim.pos.z;

        CollisionCheck_SetAC(play, &play->colChkCtx, &self->bodyCollider.base);
        CollisionCheck_SetAC(play, &play->colChkCtx, &self->shellCollider.base);
        FUN_002130a4(play, &play->colChkCtx, &self->shellCollider.base);
        Actor_SetFocus(&self->actor, 82.5f);
    }

    if (self->drawDmgEffAlpha > 0.0f) {
        if (self->drawDmgEffType != ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX) {
            Math_StepToF(&self->drawDmgEffAlpha, 0.0f, 0.05f);
            self->drawDmgEffScale = (self->drawDmgEffAlpha + 1.0f) * 0.6f;
            self->drawDmgEffScale = CLAMP_MAX(self->drawDmgEffScale, 1.2f);
        } else if (!Math_StepToF(&self->drawDmgEffFrozenSteamScale, 1.2f, 30.0f * 0.001f)) {
            Actor_PlaySfx_Flagged(&self->actor, NA_SE_EV_ICE_FREEZE);
        }
    }
}
#endif

static s8 sLimbToBodyParts[BIGOKUTA_LIMB_MAX] = {
    BODYPART_NONE,       BODYPART_NONE,       BIGOKUTA_BODYPART_1, BODYPART_NONE,       BIGOKUTA_BODYPART_0,
    BIGOKUTA_BODYPART_8, BIGOKUTA_BODYPART_4, BODYPART_NONE,       BIGOKUTA_BODYPART_5, BODYPART_NONE,
    BODYPART_NONE,       BODYPART_NONE,       BODYPART_NONE,       BIGOKUTA_BODYPART_2, BODYPART_NONE,
    BIGOKUTA_BODYPART_3, BODYPART_NONE,       BIGOKUTA_BODYPART_7, BIGOKUTA_BODYPART_6,
};

static Vec3f D_80AC45D0[] = {
    { 0.0f, 2000.0f, 1000.0f },    // BIGOKUTA_BODYPART_8
    { 0.0f, 2000.0f, -2000.0f },   // BIGOKUTA_BODYPART_9
    { 1700.0f, 700.0f, -600.0f },  // BIGOKUTA_BODYPART_10
    { -1700.0f, 700.0f, -600.0f }, // BIGOKUTA_BODYPART_11
    { 0.0f, 500.0f, -2500.0f },    // BIGOKUTA_BODYPART_12
};

#ifdef NON_MATCHING
// 24 words off: the game forms &bodyPartsPos[bodyPartIndex] once for the 800.0f offset and the copy and keeps the
// address in r0 for the copy; here it is folded into each store's offset.
void EnBigokuta_PostLimbDraw(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    EnBigokuta* self = (EnBigokuta*)thisx;
    s32 i;
    s8 bodyPartIndex = sLimbToBodyParts[limbIndex];

    if (bodyPartIndex != BODYPART_NONE) {
        if (bodyPartIndex < BIGOKUTA_BODYPART_6) {
            self->bodyPartsPos[bodyPartIndex].x = mtx->mf[0][3] + mtx->mf[0][0] * 800.0f;
            self->bodyPartsPos[bodyPartIndex].y = mtx->mf[1][3] + mtx->mf[1][0] * 800.0f;
            self->bodyPartsPos[bodyPartIndex].z = mtx->mf[2][3] + mtx->mf[2][0] * 800.0f;
        } else if (bodyPartIndex < BIGOKUTA_BODYPART_8) {
            CopyF32(&self->bodyPartsPos[bodyPartIndex].x, &mtx->mf[0][3]);
            CopyF32(&self->bodyPartsPos[bodyPartIndex].y, &mtx->mf[1][3]);
            CopyF32(&self->bodyPartsPos[bodyPartIndex].z, &mtx->mf[2][3]);
        } else {
            for (i = 0; i < ARRAY_COUNT(D_80AC45D0); i++) {
                FUN_00224540(&self->bodyPartsPos[bodyPartIndex + i], mtx, &D_80AC45D0[i]);
            }
        }
    }
}
#endif
}
