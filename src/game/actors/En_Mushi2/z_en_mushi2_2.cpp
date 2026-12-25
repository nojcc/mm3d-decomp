/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Mushi2/z_en_mushi2.c.
 * func_80A69388 (0x49272C) as mm's but for the matrix, a copy of the identity on the stack where mm has the static
 * D_80A6B9C4, with rows and columns the other way round; its nine elements are copied through core registers (CopyF32).
 */
#include "game/actors/En_Mushi2/z_en_mushi2.h"

extern "C" {

#ifdef NON_MATCHING
// 2 words off: the game loads the last element, unk_328.z, from self + 0x400, the base armcc picks for a VFP load, and
// CopyF32's comes from self + 0x600.
void func_80A69388(EnMushi2* self) {
    Mtx34 mtx(Mtx34::Identity());

    CopyF32(&mtx.mf[0][0], &self->unk_310.x);
    CopyF32(&mtx.mf[1][0], &self->unk_310.y);
    CopyF32(&mtx.mf[2][0], &self->unk_310.z);

    CopyF32(&mtx.mf[0][1], &self->unk_31C.x);
    CopyF32(&mtx.mf[1][1], &self->unk_31C.y);
    CopyF32(&mtx.mf[2][1], &self->unk_31C.z);

    CopyF32(&mtx.mf[0][2], &self->unk_328.x);
    CopyF32(&mtx.mf[1][2], &self->unk_328.y);
    CopyF32(&mtx.mf[2][2], &self->unk_328.z);

    FUN_002272ec(&mtx, &self->actor.world.rot, false);
    self->actor.shape.rot = self->actor.world.rot;
}
#endif
}
