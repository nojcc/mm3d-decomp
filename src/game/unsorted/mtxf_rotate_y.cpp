/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/sys_matrix.c: Matrix_RotateYF.
 * MM3D's takes the matrix as an argument in place of the matrix stack's current one; its matrices have three rows,
 * so the w row is not there. It has no locals zero and one (1.0f is loaded only for MTXMODE_NEW, 0x226140), sets sin
 * before cos where y is 0 (0x226148, 0x22614C; mm cos first) and writes the elements in row order, not mm's: the zeros
 * and sin follow it (0x226180 to 0x226198), with cos, 1.0f and -sin stored ahead of them (0x22616C to 0x22617C). No
 * assert string names the file, so the name is a placeholder. */
#include "global.h"

extern "C" {

void FUN_00226120(MtxF* cmf, s32 mode, f32 y) {
    f32 sin;
    f32 cos;
    f32 tempX;
    f32 tempZ;

    if (mode == MTXMODE_APPLY) {
        if (y != 0) {
            sin = sinf(y);
            cos = cosf(y);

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
            sin = sinf(y);
            cos = cosf(y);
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
}
