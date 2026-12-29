/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Rat/z_en_rat.c.
 * EnRat_InitializeAxes (0x4B07E8), in its own unit: its callers do not inline it. `this` is `self`. MM3D's:
 * - the rotation is built in a matrix of its own, not on the matrix stack: Y at 0x4B0814 (FUN_00226120, through
 *   Mtx_RotateYS with MTXMODE_NEW), X at 0x4B0830 (FUN_0021e974), Z at 0x4B084C (FUN_0022ae28);
 * - the three vector products are inlined and read that matrix: Z from 0x4B0850, Y from 0x4B088C, X from 0x4B08CC. */
#include "game/actors/En_Rat/z_en_rat.h"

extern "C" {

void EnRat_InitializeAxes(EnRat* self) {
    MtxF mf;

    Mtx_RotateYS(&mf, self->actor.shape.rot.y, MTXMODE_NEW);
    FUN_0021e974(&mf, MTXMODE_APPLY, BINANG_TO_RAD(self->actor.shape.rot.x));
    FUN_0022ae28(&mf, MTXMODE_APPLY, BINANG_TO_RAD(self->actor.shape.rot.z));

    Mtx_MultVecZ(&mf, 1.0f, &self->axisForwards);
    Mtx_MultVecY(&mf, 1.0f, &self->axisUp);
    Mtx_MultVecX(&mf, 1.0f, &self->axisLeft);
}
}
