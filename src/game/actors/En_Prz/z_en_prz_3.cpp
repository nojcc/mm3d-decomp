/* armcc 5.04 b82 EnPrz_OverrideLimbDraw is NON_MATCHING: see the comment on it. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Prz/z_en_prz.c.
 * EnPrz_OverrideLimbDraw (0x327E84): MM3D gives it the limb's matrix, which it turns where mm changes rot. The limb is
 * 1 (0x327E88). */
#include "game/actors/En_Prz/z_en_prz.h"

extern "C" {

#ifdef NON_MATCHING
// About 47 words off, 20 words to the game's 55: the game has the rotation about y inlined. It matches with an inline
// copy of mm's Matrix_RotateYS that loads 0.0f first, which mm's does not do and nothing else here needs.
s32 EnPrz_OverrideLimbDraw(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    EnPrz* self = (EnPrz*)thisx;

    if (limbIndex == 1) {
        Mtx_RotateYS(mtx, TRUNCF_BINANG(self->unk_218) * -100, MTXMODE_APPLY);
    }
    return false;
}
#endif
}
