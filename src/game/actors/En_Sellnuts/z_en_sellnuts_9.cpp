/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Sellnuts/z_en_sellnuts.c:
 * EnSellnuts_Draw, the draw slot of the profile at 0x682F20. `this` is `self`. MM3D's has no limb override and no
 * Gfx_SetupDL25_Opa, and it doesn't turn the hair by unk_342 as mm's override does. The draw does the rest of what
 * EnSellnuts_OverrideLimbDraw does in mm, on the same conditions in the same order:
 * - it shows the meshes of the bags, the hat, the scalp and the hair (0x48279C to 0x4827E4) and hides those whose
 * display lists mm clears (0x482938 to 0x482A54);
 * - it shows mesh 7 for the wide eyes and mesh 6 for the others, and hides the other of the two and mesh 8 (0x4828EC to
 *   0x48290C, 0x482A58 to 0x482A8C), where mm picks one of two display lists;
 * - the skeleton's model is loaded once, for all of these (0x48278C);
 * - it draws with SkelAnime_DrawOpa on the actor's modelMtx (0x48292C), with FUN_00493f90 for the limbs (0x48291C),
 * which scales them and turns one by unk_344 (0x4940D8) as mm's EnSellnuts_TransformLimbDraw does. */
#include "game/actors/En_Sellnuts/z_en_sellnuts.h"

extern "C" {

void EnSellnuts_Draw(Actor* thisx, PlayState* play) {
    EnSellnuts* self = (EnSellnuts*)thisx;
    Model* model = self->skelAnime.model;

    FUN_0021aa04(model, 0);
    FUN_0021aa04(model, 1);
    FUN_0021aa04(model, 2);
    FUN_0021aa04(model, 5);
    FUN_0021aa04(model, 4);
    FUN_0021aa04(model, 9);
    FUN_0021aa04(model, 10);

    if (((self->animIndex == ENSELLNUTS_ANIM_4) && (self->unk_350 == 0)) ||
        ((self->animIndex == ENSELLNUTS_ANIM_8) && (self->unk_350 == 0)) ||
        ((self->animIndex == ENSELLNUTS_ANIM_21) && (self->unk_350 == 0)) || (self->animIndex == ENSELLNUTS_ANIM_18) ||
        (self->animIndex == ENSELLNUTS_ANIM_2) || ((self->animIndex == ENSELLNUTS_ANIM_3) && (self->unk_350 == 0)) ||
        ((self->animIndex == ENSELLNUTS_ANIM_17) && (self->unk_350 == 0)) || (self->animIndex == ENSELLNUTS_ANIM_5) ||
        (self->animIndex == ENSELLNUTS_ANIM_6) || (self->animIndex == ENSELLNUTS_ANIM_7) ||
        (self->animIndex == ENSELLNUTS_ANIM_1) || (self->animIndex == ENSELLNUTS_ANIM_0) ||
        (self->animIndex == ENSELLNUTS_ANIM_16)) {
        FUN_0021aa14(model, 0);
        FUN_0021aa14(model, 1);
        FUN_0021aa14(model, 2);
        FUN_0021aa14(model, 5);
        FUN_0021aa14(model, 9);
        FUN_0021aa14(model, 10);
    } else if ((self->animIndex == ENSELLNUTS_ANIM_8) || (self->animIndex == ENSELLNUTS_ANIM_21) ||
               (self->animIndex == ENSELLNUTS_ANIM_19) ||
               ((self->animIndex == ENSELLNUTS_ANIM_3) && (self->unk_350 == 4)) ||
               ((self->animIndex == ENSELLNUTS_ANIM_17) && (self->unk_350 == 4))) {
        switch (self->unk_350) {
            case 1:
                FUN_0021aa14(model, 0);
                FUN_0021aa14(model, 1);
                FUN_0021aa14(model, 2);
                FUN_0021aa14(model, 4);
                break;

            case 3:
            case 4:
                FUN_0021aa14(model, 0);
                FUN_0021aa14(model, 1);
                FUN_0021aa14(model, 2);
                FUN_0021aa14(model, 4);
                FUN_0021aa14(model, 5);
                break;

            case 5:
                FUN_0021aa14(model, 4);
                FUN_0021aa14(model, 5);
                break;

            default:
                break;
        }
    } else if ((self->animIndex == ENSELLNUTS_ANIM_9) || (self->animIndex == ENSELLNUTS_ANIM_10)) {
        FUN_0021aa14(model, 4);
        FUN_0021aa14(model, 5);
    } else if ((self->animIndex == ENSELLNUTS_ANIM_22) || (self->animIndex == ENSELLNUTS_ANIM_20)) {
        FUN_0021aa14(model, 4);
        FUN_0021aa14(model, 5);
        FUN_0021aa14(model, 0);
    }

    if ((self->animIndex == ENSELLNUTS_ANIM_6) || (self->animIndex == ENSELLNUTS_ANIM_5) ||
        (self->animIndex == ENSELLNUTS_ANIM_7)) {
        FUN_0021aa04(model, 7);
        FUN_0021aa14(model, 6);
        FUN_0021aa14(model, 8);
    } else {
        FUN_0021aa04(model, 6);
        FUN_0021aa14(model, 7);
        FUN_0021aa14(model, 8);
    }

    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, NULL, FUN_00493f90, thisx, 0);
}
}
