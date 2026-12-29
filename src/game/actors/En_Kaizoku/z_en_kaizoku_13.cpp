/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Kaizoku/z_en_kaizoku.c.
 * EnKaizoku_Draw, the draw EnKaizoku_WaitForApproach sets (0x33CD48). `this` is `self`. MM3D's: the eyes are drawn by
 * the face animations (0x323090), a material takes its color from D_0067B528 (0x3230AC to 0x32310C), and the damage
 * effects take the model's matrix (0x323190). */
#include "game/actors/En_Kaizoku/z_en_kaizoku.h"

extern "C" {

#ifdef NON_MATCHING
// 16 words off: the float registers of the four colors (0x3230AC).
void EnKaizoku_Draw(Actor* thisx, PlayState* play) {
    EnKaizoku* self = (EnKaizoku*)thisx;
    f32 drawDmgEffAlpha;

    self->faceAnims.FUN_0021b124(0, self->eyeIndex);
    self->faceAnims.FUN_0021b098(play);
    FUN_0021aa14(self->skelAnime.model, 3);

    FUN_0020cc84(&self->skelAnime, 1, 0, D_0067B528[self->unk_E14].r / 255.0f, D_0067B528[self->unk_E14].g / 255.0f,
                 D_0067B528[self->unk_E14].b / 255.0f, D_0067B528[self->unk_E14].a / 255.0f, 0);
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_004295c4, FUN_00429738, &self->actor, 0);

    if (self->drawDmgEffTimer != 0) {
        drawDmgEffAlpha = self->drawDmgEffTimer * 0.05f;

        if ((self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_SFX) ||
            (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX)) {
            self->drawDmgEffScale += 0.3f;
            if (self->drawDmgEffScale > 0.5f) {
                self->drawDmgEffScale = 0.5f;
            }
            Math_ApproachF(&self->drawDmgEffFrozenSteamScale, self->drawDmgEffScale, 0.1f, 0.04f);
        } else {
            self->drawDmgEffScale = 0.8f;
            self->drawDmgEffFrozenSteamScale = 0.8f;
        }

        FUN_0043f288(play, &self->actor, &self->actor.modelMtx, self->bodyPartsPos, KAIZOKU_BODYPART_MAX,
                     self->drawDmgEffScale, self->drawDmgEffFrozenSteamScale, drawDmgEffAlpha, self->drawDmgEffType);
    }
}
#endif
}
