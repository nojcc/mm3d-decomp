/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/sys_matrix.c: Matrix_RotateXS and Matrix_RotateYS.
 * MM3D's take the matrix as an argument in place of the matrix stack's current one; its matrices have three rows, so
 * the w row is not there. FUN_001fe8c0 gives the sine and cosine at once (0x3E2E28, 0x3E2E88), and the angle, which is
 * passed on as it comes, is unsigned as that function's is. The elements are written in row order, not mm's: the
 * game stores them so from 0x3E2E2C to 0x3E2E5C, then the two made from the sine (0x3E2E60, 0x3E2E64). CopyF32 copies
 * the cosine where the game copies it through a core register (0x3E2E40 to 0x3E2E58). FUN_003e2f04 is NON_MATCHING. No
 * assert string names the file, so the name is a placeholder. */
#include "global.h"

extern "C" {

void FUN_003e2df0(MtxF* cmf, u16 x, s32 mode) {
    f32 sin;
    f32 cos;
    f32 tempY;
    f32 tempZ;

    if (mode == MTXMODE_APPLY) {
        if (x != 0) {
            FUN_001fe8c0(&sin, &cos, x);

            tempY = cmf->mf[0][1];
            tempZ = cmf->mf[0][2];
            cmf->mf[0][1] = tempY * cos + tempZ * sin;
            cmf->mf[0][2] = tempZ * cos - tempY * sin;

            tempY = cmf->mf[1][1];
            tempZ = cmf->mf[1][2];
            cmf->mf[1][1] = tempY * cos + tempZ * sin;
            cmf->mf[1][2] = tempZ * cos - tempY * sin;

            tempY = cmf->mf[2][1];
            tempZ = cmf->mf[2][2];
            cmf->mf[2][1] = tempY * cos + tempZ * sin;
            cmf->mf[2][2] = tempZ * cos - tempY * sin;
        }
    } else {
        if (x != 0) {
            FUN_001fe8c0(&sin, &cos, x);
        } else {
            sin = 0.0f;
            cos = 1.0f;
        }

        cmf->mf[0][0] = 1.0f;
        cmf->mf[0][1] = 0.0f;
        cmf->mf[0][2] = 0.0f;
        cmf->mf[0][3] = 0.0f;
        cmf->mf[1][0] = 0.0f;
        CopyF32(&cmf->mf[1][1], &cos);
        cmf->mf[1][2] = -sin;
        cmf->mf[1][3] = 0.0f;
        cmf->mf[2][0] = 0.0f;
        cmf->mf[2][1] = sin;
        CopyF32(&cmf->mf[2][2], &cos);
        cmf->mf[2][3] = 0.0f;
    }
}

#ifdef NON_MATCHING
// 10 words off: the game copies the cosine through a core register (0x3E2F40, 0x3E2F48, 0x3E2F6C); with CopyF32 for
// both copies it is 22 off.
void FUN_003e2f04(MtxF* cmf, u16 y, s32 mode) {
    f32 sin;
    f32 cos;
    f32 tempX;
    f32 tempZ;

    if (mode == MTXMODE_APPLY) {
        if (y != 0) {
            FUN_001fe8c0(&sin, &cos, y);

            tempX = cmf->mf[0][0];
            tempZ = cmf->mf[0][2];
            cmf->mf[0][0] = tempX * cos - tempZ * sin;
            cmf->mf[0][2] = tempX * sin + tempZ * cos;

            tempX = cmf->mf[1][0];
            tempZ = cmf->mf[1][2];
            cmf->mf[1][0] = tempX * cos - tempZ * sin;
            cmf->mf[1][2] = tempX * sin + tempZ * cos;

            tempX = cmf->mf[2][0];
            tempZ = cmf->mf[2][2];
            cmf->mf[2][0] = tempX * cos - tempZ * sin;
            cmf->mf[2][2] = tempX * sin + tempZ * cos;
        }
    } else {
        if (y != 0) {
            FUN_001fe8c0(&sin, &cos, y);
        } else {
            sin = 0.0f;
            cos = 1.0f;
        }

        cmf->mf[0][0] = cos;
        cmf->mf[0][1] = 0.0f;
        cmf->mf[0][2] = sin;
        cmf->mf[0][3] = 0.0f;
        cmf->mf[1][0] = 0.0f;
        cmf->mf[1][1] = 1.0f;
        cmf->mf[1][2] = 0.0f;
        cmf->mf[1][3] = 0.0f;
        cmf->mf[2][0] = -sin;
        cmf->mf[2][1] = 0.0f;
        cmf->mf[2][2] = cos;
        cmf->mf[2][3] = 0.0f;
    }
}
#endif
}
