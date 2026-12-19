/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/sys_matrix.c: Matrix_ReplaceRotation. MM3D's takes the
 * matrix to change first, in place of the matrix stack's current one; its matrices have the axes in the columns, so
 * mm's xx, yx, zx are mf[0][0], mf[1][0], mf[2][0] here. No assert string names the file, so the name is a
 * placeholder. */
#include "global.h"

extern "C" {

void FUN_0022cd1c(MtxF* cmf, MtxF* mf) {
    f32 acc;
    f32 component;
    f32 curColNorm;

    acc = cmf->mf[0][0];
    acc *= acc;
    component = cmf->mf[1][0];
    acc += SQ(component);
    component = cmf->mf[2][0];
    acc += SQ(component);
    curColNorm = sqrtf(acc);

    cmf->mf[0][0] = mf->mf[0][0] * curColNorm;
    cmf->mf[1][0] = mf->mf[1][0] * curColNorm;
    cmf->mf[2][0] = mf->mf[2][0] * curColNorm;

    acc = cmf->mf[0][1];
    acc *= acc;
    component = cmf->mf[1][1];
    acc += SQ(component);
    component = cmf->mf[2][1];
    acc += SQ(component);
    curColNorm = sqrtf(acc);

    cmf->mf[0][1] = mf->mf[0][1] * curColNorm;
    cmf->mf[1][1] = mf->mf[1][1] * curColNorm;
    cmf->mf[2][1] = mf->mf[2][1] * curColNorm;

    acc = cmf->mf[0][2];
    acc *= acc;
    component = cmf->mf[1][2];
    acc += SQ(component);
    component = cmf->mf[2][2];
    acc += SQ(component);
    curColNorm = sqrtf(acc);

    cmf->mf[0][2] = mf->mf[0][2] * curColNorm;
    cmf->mf[1][2] = mf->mf[1][2] * curColNorm;
    cmf->mf[2][2] = mf->mf[2][2] * curColNorm;
}
}
