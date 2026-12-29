/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Fsn/z_en_fsn.c.
 * FUN_002ef4bc (0x2EF4BC) is mm's EnFsn_OverrideLimbDraw, by the draw that passes it (0x39894C, in the actor's
 * profile): the same turn about x, on the limb's matrix. The head is limb 8 (0x2EF4C0). mm's backroom fidget and its
 * hidden toupee are not here. */
#include "game/actors/En_Fsn/z_en_fsn.h"

extern "C" {

s32 FUN_002ef4bc(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    EnFsn* self = (EnFsn*)thisx;

    if (limbIndex == 8) {
        Mtx_RotateXS(mtx, self->headRot.y, MTXMODE_APPLY);
    }
    return false;
}
}
