/* armcc 5.04 b82 DmChar08_OverrideLimbDraw is NON_MATCHING: see the comment on it. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Dm_Char08/z_dm_char08.c.
 * DmChar08_OverrideLimbDraw (0x31A4A8) is the limb callback of the draw at 0x41E6A4, which is in the actor's profile
 * (0x669D30); its test is mm's. MM3D's turns the limb's matrix, where mm sets rot->z (0x31A4FC to 0x31A52C), by -0x4E20
 * where mm has -0x5E24 (0x31A540). */
#include "global.h"

extern "C" {

#ifdef NON_MATCHING
// mm's Matrix_RotateZF on a matrix of the caller's, as FUN_0022ae28 (0x22AE28), inlined.
static inline void Mtx_RotateZF(MtxF* cmf, s32 mode, f32 x) {
    f32 sin;
    f32 cos;
    f32 tempX;
    f32 tempY;

    if (mode == MTXMODE_APPLY) {
        if (x != 0) {
            sin = sinf(x);
            cos = cosf(x);

            tempX = cmf->mf[0][0];
            tempY = cmf->mf[0][1];
            cmf->mf[0][0] = tempX * cos + tempY * sin;
            cmf->mf[0][1] = tempY * cos - tempX * sin;

            tempX = cmf->mf[1][0];
            tempY = cmf->mf[1][1];
            cmf->mf[1][0] = tempX * cos + tempY * sin;
            cmf->mf[1][1] = tempY * cos - tempX * sin;

            tempX = cmf->mf[2][0];
            tempY = cmf->mf[2][1];
            cmf->mf[2][0] = tempX * cos + tempY * sin;
            cmf->mf[2][1] = tempY * cos - tempX * sin;
        }
    } else {
        if (x != 0) {
            sin = sinf(x);
            cos = cosf(x);
        } else {
            sin = 0.0f;
            cos = 1.0f;
        }

        cmf->mf[0][0] = cos;
        cmf->mf[0][1] = -sin;
        cmf->mf[0][2] = 0.0f;
        cmf->mf[0][3] = 0.0f;
        cmf->mf[1][0] = sin;
        cmf->mf[1][1] = cos;
        cmf->mf[1][2] = 0.0f;
        cmf->mf[1][3] = 0.0f;
        cmf->mf[2][0] = 0.0f;
        cmf->mf[2][1] = 0.0f;
        cmf->mf[2][2] = 1.0f;
        cmf->mf[2][3] = 0.0f;
    }
}

// 10 words off, same length: the game loads 1.0f before the call of sinf (0x31A4E0), armcc after it. It matches with
// the sine and the cosine set to 0 and 1 first, which neither mm nor FUN_0022ae28 does: that is steering (CONTRIBUTING
// section 6).
s32 DmChar08_OverrideLimbDraw(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    if ((play->csCtx.state == CS_STATE_IDLE) && (play->sceneNum == SCENE_31MISAKI) && (limbIndex == 15)) {
        Mtx_RotateZF(mtx, MTXMODE_NEW, BINANG_TO_RAD(-0x4E20));
    }
    return false;
}
#endif
}
