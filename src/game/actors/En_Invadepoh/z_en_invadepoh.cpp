/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Invadepoh/z_en_invadepoh.c.
 * EnInvadepoh_ModelInfo_Update, with EnInvadepoh_ModelInfo_UpdateFaceAnim inlined. FUN_00388814 is mm's
 * Math_Vec3f_ToVec3s here.
 * FUN_0033440c is mm's EnInvadepoh_Romani_Destroy: entries 4, 5, 7, 8 and 9 of the destroy table at 0x67A170 (called
 * by 0x45A318), its places in mm's sDestroyFuncs. MM3D also destroys the FaceAnimations at +0xCB0 (FUN_001fdb54).
 * FUN_004d2f84 is mm's EnInvadepoh_SilentRomani_SetupIdle, with FUN_001f7488 for Rand_S16Offset and the animation
 * given by index (0x4D3084).
 * The dog's functions: EnInvadepoh_Dog_SetupWalk (0x4AFADC), EnInvadepoh_Dog_Walk (0x3EA8B0), EnInvadepoh_Dog_SetupRun
 * (0x4915BC) and EnInvadepoh_Dog_Jump (0x2CE9A0). MM3D gives the animations by index (6 at 0x4AFAE8, 3 at
 * 0x4915C8). FUN_001f7488 stands for Rand_S16Offset, with the base and range scaled by 1.5 (the game's Rand_S16Offset
 * is at 0x15E850), and FUN_004cfac0 is Animation_OnFrame with the play speed. EnInvadepoh_Dog_SetPathPointToNext and
 * EnInvadepoh_Dog_PlayWalkSfx are static here: the game has them only inlined (0x3EA8EC, 0x3EA91C). */
#include "game/actors/En_Invadepoh/z_en_invadepoh.h"

extern "C" {

static inline void EnInvadepoh_ModelInfo_UpdateFaceAnim(EnInvadepohFaceAnimInfo* faceInfo) {
    if ((faceInfo->animations != NULL) && (faceInfo->curAnim != NULL)) {
        D_0067A0A0[faceInfo->type](faceInfo, faceInfo->animations);
    }
}

void EnInvadepoh_ModelInfo_Update(EnInvadepohModelInfo* modelInfo) {
    Vec3s rotStep;
    Vec3f scaledRotStep;

    rotStep.x = modelInfo->headRotTarget.x - modelInfo->headRot.x;
    rotStep.y = modelInfo->headRotTarget.y - modelInfo->headRot.y;
    rotStep.z = modelInfo->headRotTarget.z - modelInfo->headRot.z;

    Math_Vec3s_ToVec3f(&scaledRotStep, &rotStep);
    Math_Vec3f_Scale(&scaledRotStep, modelInfo->headRotStepScale);
    FUN_00388814(&rotStep, &scaledRotStep);

    rotStep.x = ABS(rotStep.x);
    rotStep.y = ABS(rotStep.y);
    rotStep.z = ABS(rotStep.z);

    rotStep.x = CLAMP_MAX(rotStep.x, modelInfo->headRotMaxStep);
    rotStep.y = CLAMP_MAX(rotStep.y, modelInfo->headRotMaxStep);
    rotStep.z = CLAMP_MAX(rotStep.z, modelInfo->headRotMaxStep);

    Math_ScaledStepToS(&modelInfo->headRot.x, modelInfo->headRotTarget.x, rotStep.x);
    Math_ScaledStepToS(&modelInfo->headRot.y, modelInfo->headRotTarget.y, rotStep.y);
    Math_ScaledStepToS(&modelInfo->headRot.z, modelInfo->headRotTarget.z, rotStep.z);
    Math_StepToF(&modelInfo->torsoRotScaleY, modelInfo->torsoRotScaleTargetY, modelInfo->torsoRotScaleStepY);

    if (modelInfo->torsoRotX != modelInfo->torsoTargetRotX) {
        s16 torsoRotStep = modelInfo->torsoTargetRotX - modelInfo->torsoRotX;

        torsoRotStep *= modelInfo->torsoRotStepScale;
        torsoRotStep = ABS(torsoRotStep);
        torsoRotStep = CLAMP(torsoRotStep, 100, modelInfo->torsoRotMaxStep);
        Math_ScaledStepToS(&modelInfo->torsoRotX, modelInfo->torsoTargetRotX, torsoRotStep);
    }

    EnInvadepoh_ModelInfo_UpdateFaceAnim(&modelInfo->eyeAnim);
    EnInvadepoh_ModelInfo_UpdateFaceAnim(&modelInfo->mouthAnim);
}

void FUN_0033440c(EnInvadepoh* self, PlayState* play) {
    Collider_DestroyCylinder(play, &self->collider);
    FUN_001fdb54(&self->faceAnims);
}

void FUN_004d2f84(EnInvadepoh* self) {
    EnInvadepohModelInfo* modelInfo = &self->modelInfo;
    f32 rand = Rand_ZeroOne();

    self->timer = FUN_001f7488(150, 150);

    if (rand < 0.5f) {
        self->silentRomaniStareState = SILENT_ROMANI_STARE_STATE_STARE_AT_NEARBY_PLAYER;
        Math_Vec3s_Copy(&modelInfo->headRotTarget, &gZeroVec3s);
        modelInfo->headRotStepScale = 0.1f;
        modelInfo->headRotMaxStep = 0x3E8;
    } else if (rand < 0.75f) {
        self->silentRomaniStareState = SILENT_ROMANI_STARE_STATE_STARE_RANDOM_FAST;
        modelInfo->headRotTarget.x = FUN_001f7488(0, 0x7D0);
        modelInfo->headRotTarget.y = 0;
        modelInfo->headRotTarget.z = 0;
        modelInfo->headRotStepScale = 0.06f;
        modelInfo->headRotMaxStep = 0x3E8;
    } else if (rand < 0.8f) {
        self->silentRomaniStareState = SILENT_ROMANI_STARE_STATE_STARE_RANDOM_MEDIUM;
        modelInfo->headRotTarget.x = FUN_001f7488(-0x7D0, 0x7D0);
        modelInfo->headRotTarget.y = 0;
        modelInfo->headRotTarget.z = 0;
        modelInfo->headRotStepScale = 0.05f;
        modelInfo->headRotMaxStep = 0x3E8;
    } else {
        self->silentRomaniStareState = SILENT_ROMANI_STARE_STATE_STARE_RANDOM_SLOW;
        modelInfo->headRotTarget.x = 0;
        modelInfo->headRotTarget.y = 0;
        modelInfo->headRotTarget.z = FUN_001f7488(-0x9C4, 0x1388);
        modelInfo->headRotStepScale = 0.04f;
        modelInfo->headRotMaxStep = 0x3E8;
    }

    Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)5, -10.0f);
    self->actionFunc = FUN_00445cb8;
}

static inline void EnInvadepoh_Dog_SetPathPointToNext(EnInvadepoh* self) {
    self->currentPoint += self->pathStep;

    if (self->currentPoint >= self->endPoint) {
        self->currentPoint = 0;
    } else if (self->currentPoint < 0) {
        self->currentPoint = self->endPoint - 1;
    }
}

static inline void EnInvadepoh_Dog_PlayWalkSfx(EnInvadepoh* self) {
    if (FUN_004cfac0(&self->skelAnime, 1.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 7.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_MONKEY_WALK);
    }
}

void EnInvadepoh_Dog_SetupWalk(EnInvadepoh* self) {
    Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)6, -6.0f);
    self->timer = FUN_001f7488(50, 80);
    self->actionFunc = EnInvadepoh_Dog_Walk;
}

void EnInvadepoh_Dog_Walk(EnInvadepoh* self, PlayState* play) {
    Math_StepToF(&self->actor.speed, 1.1f, 0.5f);

    if (FUN_00508088(self, play)) {
        EnInvadepoh_Dog_SetPathPointToNext(self);
    }

    EnInvadepoh_Dog_PlayWalkSfx(self);

    if (self->dogTargetPoint >= 0) {
        self->timer = 0;
    }

    if (self->timer > 0) {
        self->timer--;
    } else {
        EnInvadepoh_Dog_SetupRun(self);
    }
}

void EnInvadepoh_Dog_SetupRun(EnInvadepoh* self) {
    Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)3, -6.0f);
    self->timer = FUN_001f7488(50, 200);
    self->actionFunc = FUN_003beb18;
}

void EnInvadepoh_Dog_Jump(EnInvadepoh* self, PlayState* play) {
    Math_StepToF(&self->actor.speed, 0.5f, 1.0f);
    EnInvadepoh_Dog_Move(self, play);

    if (self->isAnimFinished) {
        EnInvadepoh_Dog_SetupRun(self);
    }
}
}
