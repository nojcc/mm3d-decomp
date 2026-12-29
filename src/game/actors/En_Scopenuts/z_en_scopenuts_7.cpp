/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Scopenuts/z_en_scopenuts.c.
 * EnScopenuts_Draw. `this` is `self`; the call that takes the whole actor takes thisx. mm's
 * EnScopenuts_OverrideLimbDraw leaves out limbs as they are drawn. MM3D shows and hides the model's joints before it
 * draws, on the same tests of animIndex and unk_35A: seven joints are shown first (0x4A4C74 to 0x4A4CC4), then each
 * case hides its own (0x4A4D50, 0x4A4DA4, 0x4A4DE0, 0x4A4E04). The eyes are joints 6 to 8, of which one or the other is
 * shown, where mm picks one of two display lists (0x4A4E1C to 0x4A4E58, 0x4A4E84). The game loads the model once and
 * keeps it (0x4A4C6C). There is no Gfx_SetupDL25_Opa and no callback before a limb, and FUN_004b0d3c is the one after
 * it (0x4A4E5C to 0x4A4E78); it also does the scaling and the hair's rotation of mm's EnScopenuts_TransformLimbDraw
 * (0x4B0D4C to 0x4B0F10).
 */
#include "game/actors/En_Scopenuts/z_en_scopenuts.h"

extern "C" {

void EnScopenuts_Draw(Actor* thisx, PlayState* play) {
    EnScopenuts* self = (EnScopenuts*)thisx;
    Model* model = self->skelAnime.model;

    FUN_0021aa04(model, 0);
    FUN_0021aa04(model, 1);
    FUN_0021aa04(model, 2);
    FUN_0021aa04(model, 5);
    FUN_0021aa04(model, 4);
    FUN_0021aa04(model, 9);
    FUN_0021aa04(model, 10);

    if (((self->animIndex == 4) && (self->unk_35A == 0)) || ((self->animIndex == 8) && (self->unk_35A == 0)) ||
        (self->animIndex == 18) || (self->animIndex == 2) || (self->animIndex == 3) || (self->animIndex == 17) ||
        (self->animIndex == 16)) {
        FUN_0021aa14(model, 0);
        FUN_0021aa14(model, 1);
        FUN_0021aa14(model, 2);
        FUN_0021aa14(model, 5);
        FUN_0021aa14(model, 9);
        FUN_0021aa14(model, 10);
    } else if ((self->animIndex == 8) || (self->animIndex == 19)) {
        switch (self->unk_35A) {
            case 1:
                FUN_0021aa14(model, 0);
                FUN_0021aa14(model, 1);
                FUN_0021aa14(model, 2);
                FUN_0021aa14(model, 4);
                break;

            case 2:
            case 3:
                FUN_0021aa14(model, 0);
                FUN_0021aa14(model, 1);
                FUN_0021aa14(model, 2);
                FUN_0021aa14(model, 4);
                FUN_0021aa14(model, 5);
                break;

            default:
                break;
        }
    } else if ((self->animIndex == 9) || (self->animIndex == 10)) {
        FUN_0021aa14(model, 4);
        FUN_0021aa14(model, 5);
    }

    if ((self->unk_33C == 0x162F) || (self->unk_33C == 0x1630)) {
        FUN_0021aa04(model, 8);
        FUN_0021aa14(model, 6);
        FUN_0021aa14(model, 7);
    } else {
        FUN_0021aa04(model, 6);
        FUN_0021aa14(model, 7);
        FUN_0021aa14(model, 8);
    }

    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, NULL, FUN_004b0d3c, thisx, 0);
}
}
