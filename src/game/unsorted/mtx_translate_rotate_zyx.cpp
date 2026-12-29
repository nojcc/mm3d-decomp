/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/sys_matrix.c.
 * FUN_0046bcc8 is mm's Matrix_TranslateRotateZYX on a matrix of the caller's (in r0, 0x46BCCC), which has three rows:
 * the lines for mm's fourth are gone (the third row's last store, 0x46BDC0, is followed by the rot->y test, 0x46BDC4).
 */
#include "global.h"

extern "C" {

void FUN_0046bcc8(MtxF* cmf, Vec3f* translation, Vec3s* rot) {
    f32 sin = Math_SinS(rot->z);
    f32 cos = Math_CosS(rot->z);
    f32 temp1;
    f32 temp2;

    temp1 = cmf->mf[0][0];
    temp2 = cmf->mf[0][1];
    cmf->mf[0][3] += temp1 * translation->x + temp2 * translation->y + cmf->mf[0][2] * translation->z;
    cmf->mf[0][0] = temp1 * cos + temp2 * sin;
    cmf->mf[0][1] = temp2 * cos - temp1 * sin;

    temp1 = cmf->mf[1][0];
    temp2 = cmf->mf[1][1];
    cmf->mf[1][3] += temp1 * translation->x + temp2 * translation->y + cmf->mf[1][2] * translation->z;
    cmf->mf[1][0] = temp1 * cos + temp2 * sin;
    cmf->mf[1][1] = temp2 * cos - temp1 * sin;

    temp1 = cmf->mf[2][0];
    temp2 = cmf->mf[2][1];
    cmf->mf[2][3] += temp1 * translation->x + temp2 * translation->y + cmf->mf[2][2] * translation->z;
    cmf->mf[2][0] = temp1 * cos + temp2 * sin;
    cmf->mf[2][1] = temp2 * cos - temp1 * sin;

    if (rot->y != 0) {
        sin = Math_SinS(rot->y);
        cos = Math_CosS(rot->y);

        temp1 = cmf->mf[0][0];
        temp2 = cmf->mf[0][2];
        cmf->mf[0][0] = temp1 * cos - temp2 * sin;
        cmf->mf[0][2] = temp1 * sin + temp2 * cos;

        temp1 = cmf->mf[1][0];
        temp2 = cmf->mf[1][2];
        cmf->mf[1][0] = temp1 * cos - temp2 * sin;
        cmf->mf[1][2] = temp1 * sin + temp2 * cos;

        temp1 = cmf->mf[2][0];
        temp2 = cmf->mf[2][2];
        cmf->mf[2][0] = temp1 * cos - temp2 * sin;
        cmf->mf[2][2] = temp1 * sin + temp2 * cos;
    }

    if (rot->x != 0) {
        sin = Math_SinS(rot->x);
        cos = Math_CosS(rot->x);

        temp1 = cmf->mf[0][1];
        temp2 = cmf->mf[0][2];
        cmf->mf[0][1] = temp1 * cos + temp2 * sin;
        cmf->mf[0][2] = temp2 * cos - temp1 * sin;

        temp1 = cmf->mf[1][1];
        temp2 = cmf->mf[1][2];
        cmf->mf[1][1] = temp1 * cos + temp2 * sin;
        cmf->mf[1][2] = temp2 * cos - temp1 * sin;

        temp1 = cmf->mf[2][1];
        temp2 = cmf->mf[2][2];
        cmf->mf[2][1] = temp1 * cos + temp2 * sin;
        cmf->mf[2][2] = temp2 * cos - temp1 * sin;
    }
}
}
