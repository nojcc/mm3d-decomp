/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dno/z_en_dno.c: EnDno_Draw, the draw slot
 * of the profile at 0x673E10, and EnDno_OverrideLimbDraw, which it passes on (0x39695C). `this` is `self`. MM3D's:
 * - EnDno_Draw shows six meshes (0x39682C to 0x396870) and hides those that unk_452 leaves out (0x396874 to 0x396928),
 *   where mm's EnDno_PostLimbDraw leaves out the candle's and the parasol's limbs. Case 1 hides four, and mm
 *   leaves out five. FUN_003e26bc is passed where mm passes EnDno_PostLimbDraw;
 * - with any other value than 0 to 4 all six stay shown (0x396884), where mm draws no limb;
 * - the skeleton's model is loaded once, for all of these (0x396824);
 * - it draws with SkelAnime_DrawOpa on the actor's modelMtx (0x396948);
 * - EnDno_OverrideLimbDraw turns limb 1 with FUN_0021e974 on the limb's matrix (0x411B50, 0x411B7C), where mm adds the
 *   angle to rot->x of DEKU_BUTLER_LIMB_EYES, another number. It has no display list to clear. */
#include "game/actors/En_Dno/z_en_dno.h"

extern "C" {

s32 EnDno_OverrideLimbDraw(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    EnDno* self = (EnDno*)thisx;

    if (limbIndex == 1) {
        FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_466));
    }
    return false;
}

void EnDno_Draw(Actor* thisx, PlayState* play) {
    EnDno* self = (EnDno*)thisx;
    Model* model = self->skelAnime.model;

    FUN_0021aa04(model, 3);
    FUN_0021aa04(model, 4);
    FUN_0021aa04(model, 0);
    FUN_0021aa04(model, 6);
    FUN_0021aa04(model, 7);
    FUN_0021aa04(model, 8);

    switch (self->unk_452) {
        case 0:
            FUN_0021aa14(model, 3);
            FUN_0021aa14(model, 4);
            FUN_0021aa14(model, 0);
            FUN_0021aa14(model, 6);
            FUN_0021aa14(model, 7);
            FUN_0021aa14(model, 8);
            break;
        case 1:
            FUN_0021aa14(model, 0);
            FUN_0021aa14(model, 6);
            FUN_0021aa14(model, 7);
            FUN_0021aa14(model, 8);
            break;
        case 2:
            FUN_0021aa14(model, 6);
            FUN_0021aa14(model, 7);
            break;
        case 3:
            FUN_0021aa14(model, 7);
            FUN_0021aa14(model, 8);
            break;
        case 4:
            FUN_0021aa14(model, 6);
            FUN_0021aa14(model, 8);
            break;
    }

    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)EnDno_OverrideLimbDraw, FUN_003e26bc, thisx, 0);
}
}
