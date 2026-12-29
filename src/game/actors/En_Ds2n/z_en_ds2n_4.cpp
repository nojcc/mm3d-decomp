/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ds2n/z_en_ds2n.c.
 * FUN_002ef3e8 (0x2EF3E8) is mm's EnDs2n_OverrideLimbDraw, by the draw that passes it (0x3CD448, in the actor's
 * profile): the same turn about x, on the limb's matrix. The head is limb 16 (0x2EF3EC). */
#include "game/actors/En_Ds2n/z_en_ds2n.h"

extern "C" {

s32 FUN_002ef3e8(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    EnDs2n* self = (EnDs2n*)thisx;

    if (limbIndex == 16) {
        Mtx_RotateXS(mtx, self->headRot.y, MTXMODE_APPLY);
    }
    return false;
}
}
