/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Crow/z_en_crow.c.
 * EnCrow_Draw. `this` is `self`. MM3D's: it fades the model through its material, by unk_1EE over unk_1EF
 * (FUN_003e2dc8) and, in the action FUN_0055478c, by the timer. */
#include "game/actors/En_Crow/z_en_crow.h"

extern "C" {

#ifdef NON_MATCHING
// 11 words off: registers.
void EnCrow_Draw(Actor* thisx, PlayState* play) {
    EnCrow* self = (EnCrow*)thisx;
    f32 ratio = FUN_003e2dc8(&self->actor);
    f32 fade;
    f32 alpha;

    if (self->actionFunc == FUN_0055478c) {
        fade = self->timer * (1.0f / 15.0f);
    } else {
        fade = 1.0f;
    }

    alpha = fade * ratio;
    if (alpha < 1.0f) {
        FUN_001e4d54(FUN_001f26c8(self->skelAnime.model), 4);
        FUN_005e7cdc(FUN_001f26c8(self->skelAnime.model), 4, 0.0f, 0.0f, 0.0f, alpha);
        FUN_001b6518(FUN_001f26c8(self->skelAnime.model), 1);
        ModelMaterial_SetUnk4F2(FUN_001f26c8(self->skelAnime.model), false);
    } else {
        FUN_001b6538(FUN_001f26c8(self->skelAnime.model), 4);
        FUN_001b6518(FUN_001f26c8(self->skelAnime.model), 0);
    }

    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_00375060, EnCrow_PostLimbDraw, &self->actor,
                      0);
    FUN_0043f288(play, &self->actor, &self->actor.modelMtx, self->bodyPartsPos, GUAY_BODYPART_MAX,
                 self->actor.scale.x * 100.0f * self->drawDmgEffFrozenSteamScale, self->drawDmgEffScale,
                 self->drawDmgEffAlpha, self->drawDmgEffType);
}
#endif
}
