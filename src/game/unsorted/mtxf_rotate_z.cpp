/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/sys_matrix.c: Matrix_RotateZF.
 * MM3D's takes the matrix as an argument in place of the matrix stack's current one; its matrices have three rows,
 * so the w row is not there. It writes 1.0f where mm stores its local one. Its address is far from Matrix_RotateXF's
 * copy (unsorted/mtxf_rotate.cpp), so it is a unit of its own. No assert string names the file, so the name is a
 * placeholder. */
#include "global.h"

extern "C" {

void FUN_0022ae28(MtxF* cmf, s32 mode, f32 x) {
    f32 sin;
    f32 cos;
    f32 tempX;
    f32 tempY;
    f32 zero = 0.0;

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
            sin = zero;
            cos = 1.0f;
        }

        cmf->mf[0][0] = cos;
        cmf->mf[0][1] = -sin;
        cmf->mf[0][2] = zero;
        cmf->mf[0][3] = zero;
        cmf->mf[1][0] = sin;
        cmf->mf[1][1] = cos;
        cmf->mf[1][2] = zero;
        cmf->mf[1][3] = zero;
        cmf->mf[2][0] = zero;
        cmf->mf[2][1] = zero;
        cmf->mf[2][2] = 1.0f;
        cmf->mf[2][3] = zero;
    }
}
}
