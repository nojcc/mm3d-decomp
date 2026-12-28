/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Invadepoh/z_en_invadepoh.c.
 * EnInvadepoh_ModelInfo_Update, with EnInvadepoh_ModelInfo_UpdateFaceAnim inlined. FUN_00388814 is mm's
 * Math_Vec3f_ToVec3s here.
 * FUN_0033440c is mm's EnInvadepoh_Romani_Destroy: entries 4, 5, 7, 8 and 9 of the destroy table at 0x67A170 (called
 * by 0x45A318), its places in mm's sDestroyFuncs. MM3D also destroys the FaceAnimations at +0xCB0 (FUN_001fdb54). */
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
}
