/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bomjimb/z_en_bomjimb.c.
 * EnBomjimb_Draw. `this` is `self`; the calls that take the whole actor take thisx. MM3D's: the face animations show
 * the frames mm picks textures by (0x453C4C, 0x453C5C), and the material's colour and the parts 4, 5 and 6 follow
 * unk_2C8 (0x453C8C), where mm picks a texture and a display list for it, as in EnBomBowlMan_Draw; part 0 is hidden
 * (0x453C78). mm's display list and render mode setup isn't in it. */
#include "game/actors/En_Bomjimb/z_en_bomjimb.h"

extern "C" {

void EnBomjimb_Draw(Actor* thisx, PlayState* play) {
    EnBomjimb* self = (EnBomjimb*)thisx;

    self->faceAnims.FUN_0021b124(0, self->unk_2C2);
    self->faceAnims.FUN_0021b124(1, self->unk_2C8);
    self->faceAnims.FUN_0021b098(play);

    Model* model = self->skelAnime.model;

    FUN_0021aa14(model, 0);
    if (self->unk_2C8 == 0) {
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
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)EnBomjimb_OverrideLimbDraw, NULL, thisx, 0);
}
}
