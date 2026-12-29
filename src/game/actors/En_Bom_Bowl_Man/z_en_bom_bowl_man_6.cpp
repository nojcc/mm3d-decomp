/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bom_Bowl_Man/z_en_bom_bowl_man.c.
 * EnBomBowlMan_Draw. mm's `this` is `self`. MM3D's: the face animations show the frames mm picks textures by (0x4D8308,
 * 0x4D8318), part 0 is hidden, and the material's colour and the parts 4, 5 and 6 follow unk_2F4 (0x4D8348), where mm
 * picks a texture for it. The limb callback FUN_004b6d24 only returns 0, where mm's turns the head and hides limbs. */
#include "game/actors/En_Bom_Bowl_Man/z_en_bom_bowl_man.h"

extern "C" {

void EnBomBowlMan_Draw(Actor* thisx, PlayState* play) {
    EnBomBowlMan* self = (EnBomBowlMan*)thisx;
    Model* model;

    self->faceAnims.FUN_0021b124(0, self->unk_2F0);
    self->faceAnims.FUN_0021b124(1, self->unk_2F4);
    self->faceAnims.FUN_0021b098(play);
    model = self->skelAnime.model;
    FUN_0021aa14(model, 0);

    if (self->unk_2F4 == 0) {
        FUN_0020cc84(&self->skelAnime, 0, 0, 132.0f / 255.0f, 0.0f, 0.0f, 1.0f, 0);
        FUN_0021aa14(model, 5);
        FUN_0021aa14(model, 6);
        FUN_0021aa04(model, 4);
    } else {
        FUN_0020cc84(&self->skelAnime, 0, 0, 0.0f, 90.0f / 255.0f, 1.0f, 1.0f, 0);
        FUN_0021aa14(model, 4);
        FUN_0021aa14(model, 6);
        FUN_0021aa04(model, 5);
    }

    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_004b6d24, NULL, thisx, 0);
}
}
