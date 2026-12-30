/* armcc 5.04 b82 matched TU. */
/* FUN_00478754 (0x478754): sets the frame of the snapper's face, draws the snapper and calls func_80A292A8. Written
 * from the game's code.
 * FUN_003b66b4, which it draws with, is EnBigpamet_OverrideLimbDraw2 from zeldaret/mm (https://github.com/zeldaret/mm,
 * CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bigpamet/z_en_bigpamet.c.
 * `this` is `self`. MM3D's: it scales the limb's matrix, which it is given, where mm scales the current one (0x3B66F8,
 * 0x3B676C), and the limbs have other numbers (0x3B66CC to 0x3B66E8; object_tl.h). unk_CD4 and unk_CD8 are mm's unk_2A4
 * and unk_2A8. */
#include "global.h"
#include "game/actors/En_Bigpamet/z_en_bigpamet.h"
#include "object_tl.h"

extern "C" {

s32 FUN_003b66b4(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    EnBigpamet* self = (EnBigpamet*)thisx;

    if ((self->actionFunc == func_80A2855C) || (self->actionFunc == func_80A28A98)) {
        if (limbIndex == SNAPPER_LIMB_HEAD) {
            Mtx_Scale(mtx, self->unk_CD4, self->unk_CD8, self->unk_CD4);
        } else if ((limbIndex == SNAPPER_LIMB_BACK_RIGHT_LEG) || (limbIndex == SNAPPER_LIMB_BACK_LEFT_LEG) ||
                   (limbIndex == SNAPPER_LIMB_FRONT_RIGHT_LEG) || (limbIndex == SNAPPER_LIMB_FRONT_LEFT_LEG)) {
            Mtx_Scale(mtx, self->unk_CD4, self->unk_CD8, self->unk_CD8);
        }
    }

    return false;
}

void FUN_00478754(EnBigpamet* self, PlayState* play) {
    self->faceAnims.FUN_0021b124(0, D_0067107C[self->unk_CCC]);
    SkelAnime_DrawOpa(&self->snapperSkelAnime, &self->actor.modelMtx, (void*)FUN_003b66b4, FUN_003b67f0, &self->actor,
                      0);
    func_80A292A8(self, play);
}
}
