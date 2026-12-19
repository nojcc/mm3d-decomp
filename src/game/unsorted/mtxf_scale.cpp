/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/sys_matrix.c: Matrix_Scale, with SkinMatrix_SetScale
 * inlined. MM3D's takes the matrix and the mode first, in place of the matrix stack's current one; its matrices have
 * three rows, with the axes in the columns, so the translation column is not scaled and there is no w row to set.
 * No assert string names the file, so the name is a placeholder. */
#include "global.h"

extern "C" {

void FUN_0021d250(MtxF* cmf, s32 mode, f32 x, f32 y, f32 z) {
    if (mode == MTXMODE_APPLY) {
        cmf->mf[0][0] *= x;
        cmf->mf[1][0] *= x;
        cmf->mf[2][0] *= x;
        cmf->mf[0][1] *= y;
        cmf->mf[1][1] *= y;
        cmf->mf[2][1] *= y;
        cmf->mf[0][2] *= z;
        cmf->mf[1][2] *= z;
        cmf->mf[2][2] *= z;
    } else {
        cmf->mf[0][1] = 0.0f;
        cmf->mf[0][2] = 0.0f;
        cmf->mf[0][3] = 0.0f;
        cmf->mf[1][0] = 0.0f;
        cmf->mf[1][2] = 0.0f;
        cmf->mf[1][3] = 0.0f;
        cmf->mf[2][0] = 0.0f;
        cmf->mf[2][1] = 0.0f;
        cmf->mf[2][3] = 0.0f;
        cmf->mf[0][0] = x;
        cmf->mf[1][1] = y;
        cmf->mf[2][2] = z;
    }
}
}
