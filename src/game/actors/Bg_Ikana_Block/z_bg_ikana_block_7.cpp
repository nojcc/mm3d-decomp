/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Ikana_Block/z_bg_ikana_block.c.
 * func_80B7ED54, on a matrix of its own in place of mm's current matrix. `this` is `self`. */
#include "game/actors/Bg_Ikana_Block/z_bg_ikana_block.h"

extern "C" {

#ifdef NON_MATCHING
// 26 words off: float registers.
static inline void Mtx_MultVecY(MtxF* mtx, f32 y, Vec3f* dest) {
    dest->x = mtx->mf[0][3] + mtx->mf[0][1] * y;
    dest->y = mtx->mf[1][3] + mtx->mf[1][1] * y;
    dest->z = mtx->mf[2][3] + mtx->mf[2][1] * y;
}

void func_80B7ED54(BgIkanaBlock* self) {
    MtxF mtx;
    Vec3f sp18;

    Mtx_RotateYS(&mtx, self->dyna.actor.shape.rot.y, MTXMODE_NEW);
    Mtx_RotateXS(&mtx, self->dyna.actor.shape.rot.x, MTXMODE_APPLY);
    Mtx_RotateZS(&mtx, self->dyna.actor.shape.rot.z, MTXMODE_APPLY);
    Mtx_MultVecY(&mtx, 30.0f, &sp18);
    self->unk_220 = sp18.y - 30.0f;
}
#endif
}
