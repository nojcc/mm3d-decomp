/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/sys_matrix.c: Matrix_RotateXF.
 * MM3D's takes the matrix as an argument in place of the matrix stack's current one; its matrices have three rows,
 * so the w row is not there. Its local zero is mm's (sys_matrix.c:372); it writes 1.0f where mm
 * stores its local one. No assert string names the file, so
 * the name is a placeholder. */
#include "global.h"

extern "C" {

void FUN_0021e974(MtxF* cmf, s32 mode, f32 x) {
    f32 sin;
    f32 cos;
    f32 tempY;
    f32 tempZ;
    f32 zero = 0.0;

    if (mode == MTXMODE_APPLY) {
        if (x != 0) {
            sin = sinf(x);
            cos = cosf(x);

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
            sin = sinf(x);
            cos = cosf(x);
        } else {
            sin = zero;
            cos = 1.0f;
        }

        cmf->mf[0][0] = 1.0f;
        cmf->mf[0][1] = zero;
        cmf->mf[0][2] = zero;
        cmf->mf[0][3] = zero;
        cmf->mf[1][0] = zero;
        cmf->mf[1][1] = cos;
        cmf->mf[1][2] = -sin;
        cmf->mf[1][3] = zero;
        cmf->mf[2][0] = zero;
        cmf->mf[2][1] = sin;
        cmf->mf[2][2] = cos;
        cmf->mf[2][3] = zero;
    }
}
}
