/* armcc 5.04 b82 EnMnk_Monkey_OverrideLimbDraw is NON_MATCHING: see the comment on it. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Mnk/z_en_mnk.c.
 * EnMnk_Monkey_OverrideLimbDraw (0x2F0568): MM3D gives it the limb's matrix, which it turns where mm
 * changes rot. The limb is mm's 3; the turn about z is FUN_0022ae28 (0x2F0634). */
#include "game/actors/En_Mnk/z_en_mnk.h"

extern "C" {

#ifdef NON_MATCHING
// 6 words off: the registers and loads of the turn about x's first row (0x2F05BC to 0x2F05D4). It matches when the
// inlined turn keeps 0 and 1 in two locals, which mm's Matrix_RotateXS does not have.
s32 EnMnk_Monkey_OverrideLimbDraw(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    EnMnk* self = (EnMnk*)thisx;

    if (limbIndex == 3) {
        Mtx_RotateXS(mtx, self->unk_3CC, MTXMODE_APPLY);
        FUN_0022ae28(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_3CE));
    }
    return false;
}
#endif
}
