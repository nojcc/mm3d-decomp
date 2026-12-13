/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Boss_Hakugin/z_boss_hakugin.c:
 * BossHakugin_StepVector. Its own file so the static normalize in z_boss_hakugin.cpp stays inlined there.
 * MM3D's: a fourth argument scales the one-degree cutoff, acos is FUN_0022de58, and the axis rotation and the
 * multiply take a matrix of the caller's (FUN_0022d578, FUN_00224540).
 */
#include "game/actors/Boss_Hakugin/z_boss_hakugin.h"

extern "C" {

#ifdef NON_MATCHING
// 18 words off, the same length. The game keeps norm in r4 and the target in r5; armcc swaps them, and the
// magnitude compare follows.
static s32 BossHakugin_Vec3fNormalize(Vec3f* vec) {
    f32 magnitude = Math3D_Vec3fMagnitude(vec);

    if (magnitude < 0.0001f) {
        return false;
    }

    Math_Vec3f_Scale(vec, 1.0f / magnitude);
    return true;
}

void BossHakugin_StepVector(Vec3f* norm, Vec3f* targetNorm, f32 angleStep, f32 arg3) {
    Vec3f crossProduct;
    Vec3f result;
    MtxF mtx;
    f32 dotProduct = (norm->x * targetNorm->x) + (norm->y * targetNorm->y) + (norm->z * targetNorm->z);
    f32 maxAngle;

    if (fabsf(dotProduct) < 1.0f) {
        maxAngle = FUN_0022de58(dotProduct);
    } else if (dotProduct >= 1.0f) {
        maxAngle = 0.0f;
    } else {
        maxAngle = M_PIf;
    }

    angleStep = CLAMP_MAX(angleStep, maxAngle);
    if (angleStep < arg3 * DEG_TO_RAD(1)) {
        return;
    }

    Math3D_Vec3f_Cross(norm, targetNorm, &crossProduct);
    if (BossHakugin_Vec3fNormalize(&crossProduct)) {
        FUN_0022d578(&mtx, &crossProduct, angleStep);
        FUN_00224540(&result, &mtx, norm);
        Math_Vec3f_Copy(norm, &result);
    }
}
#endif
}
