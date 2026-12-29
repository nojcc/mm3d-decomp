/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/sys_matrix.c.
 * Matrix_MtxFToZYXRot is NON_MATCHING: see the comment on it. */
#include "global.h"

extern "C" {

#ifdef NON_MATCHING
// atan2f is FUN_001e4d68. 7 words off: the game takes the square root before it reads the last element (0x4ACFA0).
void Matrix_MtxFToZYXRot(MtxF* src, Vec3s* dest, s32 nonUniformScale) {
    f32 temp;
    f32 temp2;
    f32 temp3;

    temp = src->mf[0][0];
    temp *= temp;
    temp += SQ(src->mf[1][0]);
    dest->y = RAD_TO_BINANG(FUN_001e4d68(-src->mf[2][0], sqrtf(temp)));

    if ((dest->y == 0x4000) || (dest->y == -0x4000)) {
        dest->x = 0;
        dest->z = RAD_TO_BINANG(FUN_001e4d68(-src->mf[0][1], src->mf[1][1]));
    } else {
        dest->z = RAD_TO_BINANG(FUN_001e4d68(src->mf[1][0], src->mf[0][0]));

        if (!nonUniformScale) {
            dest->x = RAD_TO_BINANG(FUN_001e4d68(src->mf[2][1], src->mf[2][2]));
        } else {
            temp = src->mf[0][1];
            temp2 = src->mf[1][1];
            temp3 = src->mf[1][2];

            temp *= temp;
            temp += SQ(temp2);
            temp2 = src->mf[2][1];
            temp += SQ(temp2);
            temp = sqrtf(temp);
            temp = temp2 / temp;

            temp2 = src->mf[0][2];
            temp2 *= temp2;
            temp2 += SQ(temp3);
            temp3 = src->mf[2][2];
            temp2 += SQ(temp3);
            temp2 = sqrtf(temp2);
            temp2 = temp3 / temp2;

            dest->x = RAD_TO_BINANG(FUN_001e4d68(temp, temp2));
        }
    }
}
#endif
}
