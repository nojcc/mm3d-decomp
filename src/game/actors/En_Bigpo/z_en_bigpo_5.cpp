/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bigpo/z_en_bigpo.c.
 * EnBigpo_DrawMainBigpo. `this` is `self`. MM3D's: it shows or hides parts of the model, burning away or not (0x3F62C4
 * to 0x3F6348), and sets its materials' colours (0x3F634C to 0x3F6468) where mm sets the drawing up; 12 parts of the
 * body have damage effects (0x3F64A8), mm's 9. */
#include "game/actors/En_Bigpo/z_en_bigpo.h"

extern "C" {

#ifdef NON_MATCHING
// About 21 words off.
void EnBigpo_DrawMainBigpo(Actor* thisx, PlayState* play) {
    EnBigpo* self = (EnBigpo*)thisx;

    FUN_0021aa14(self->skelAnime.model, 3);

    if ((self->actionFunc == EnBigpo_BurnAwayDeath) && (self->idleTimer >= 3)) {
        FUN_0021aa14(self->skelAnime.model, 0);
        FUN_0021aa04(self->skelAnime.model, 1);
        FUN_0021aa14(self->skelAnime.model, 2);
        FUN_0021aa14(self->skelAnime.model, 4);
    } else {
        FUN_0021aa04(self->skelAnime.model, 0);
        FUN_0021aa14(self->skelAnime.model, 1);
        FUN_0021aa04(self->skelAnime.model, 2);
        FUN_0021aa04(self->skelAnime.model, 4);
    }

    Color_RGBAf envColor = { 1.0f, 1.0f, 1.0f, 0.0f };
    Color_RGBAf mainColor;

    envColor.a = self->drawColor.a / 255.0f;
    mainColor.r = self->drawColor.r / 255.0f;
    mainColor.g = self->drawColor.g / 255.0f;
    mainColor.b = self->drawColor.b / 255.0f;
    mainColor.a = self->drawColor.a / 255.0f;

    FUN_002c0dd8(&self->skelAnime, 1, 3, &mainColor, 1);
    FUN_001e4adc(&self->actor, &envColor, 4, 2);
    FUN_002c0dd8(&self->skelAnime, 1, 4, &mainColor, 2);
    FUN_002c0dd8(&self->skelAnime, 2, 4, &mainColor, 2);
    FUN_002c0dd8(&self->skelAnime, 3, 4, &mainColor, 2);
    FUN_002c0dd8(&self->skelAnime, 4, 4, &mainColor, 2);
    FUN_002c0dd8(&self->skelAnime, 5, 4, &mainColor, 2);

    self->skelAnime.model->unk_D0 = (self->drawColor.a != 0) ? 1 : 0;

    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_003b7dc4, FUN_003b7dcc, &self->actor, 0);

    FUN_0043f288(play, &self->actor, &self->actor.modelMtx, self->bodyPartsPos, 12,
                 self->actor.scale.x * 71.428566f * self->drawDmgEffScale, 0.0f, self->drawDmgEffAlpha,
                 ACTOR_DRAW_DMGEFF_LIGHT_ORBS);

    FUN_001fe8a0(&self->actor.modelMtx, &self->drawMtxF);
    FUN_004e1ed0(&self->actor, play);
    if (self->actionFunc == EnBigpo_SpawnCutsceneStage6) {
        EnBigpo_DrawCircleFlames(&self->actor, play);
    }
}
#endif
}
