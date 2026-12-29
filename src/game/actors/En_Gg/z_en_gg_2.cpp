/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Gg/z_en_gg.c.
 * EnGg_OverrideLimbDraw (0x2EF920): mm's turn about z by unk_2E8, on the limb's matrix. The limb is 7 (0x2EF924),
 * where mm has OBJECT_GG_LIMB_02; FUN_00358130 passes it (0x3581D8). */
#include "game/actors/En_Gg/z_en_gg.h"

extern "C" {

s32 EnGg_OverrideLimbDraw(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    EnGg* self = (EnGg*)thisx;

    if (limbIndex == 7) {
        Mtx_RotateZS(mtx, self->unk_2E8, MTXMODE_APPLY);
    }
    return false;
}
}
