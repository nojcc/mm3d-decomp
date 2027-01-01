/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bombers2/z_en_bombers2.c.
 * FUN_00479b90, which by the fields it reads is mm's EnBombers2_Draw. `this` is `self`; the calls that take the whole
 * actor take thisx. MM3D's: the face animations show the eye frame and the frame 5 (0x479BB0, 0x479BC0), where mm picks
 * textures; parts 0, 4 and 5 are hidden and part 6 is shown (0x479BD8 to 0x479C00) and a material's colour is set
 * (0x479C24); and the skeleton is drawn through the model matrix (0x479C44). mm's display list and render mode setup
 * isn't in it. */
#include "game/actors/En_Bombers2/z_en_bombers2.h"

extern "C" {

void FUN_00479b90(Actor* thisx, PlayState* play) {
    EnBombers2* self = (EnBombers2*)thisx;

    self->faceAnims.FUN_0021b124(0, self->eyeIndex);
    self->faceAnims.FUN_0021b124(1, 5);
    self->faceAnims.FUN_0021b098(play);

    Model* model = self->skelAnime.model;

    FUN_0021aa14(model, 0);
    FUN_0021aa14(model, 4);
    FUN_0021aa14(model, 5);
    FUN_0021aa04(model, 6);
    FUN_0020cc84(&self->skelAnime, 0, 0, 198.0f / 255.0f, 140.0f / 255.0f, 0.0f, 1.0f, 0);
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_00423660, NULL, thisx, 0);
}
}
