/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Baguo/z_en_baguo.c.
 * EnBaguo_DrawBody, with EnBaguo_DrawEffects inlined. `this` is `self`. MM3D's: the body is drawn see-through while
 * FUN_003e2dc8's ratio is below 1 (0x3F56C4 to 0x3F5754), and each of the 15 effects (mm has 30) has a model of its own
 * (0x3F59F4 to 0x3F5A34). */
#include "game/actors/En_Baguo/z_en_baguo.h"

extern "C" {

#ifdef NON_MATCHING
// About 111 words off.
static void EnBaguo_DrawEffects(EnBaguo* self, PlayState* play) {
    s16 i;
    NejironEffect* effect = self->effects;

    for (i = 0; i < ARRAY_COUNT(self->effects); i++, effect++) {
        if (effect->isEnabled) {
            Mtx34 mtx(1.0f, 0.0f, 0.0f, effect->pos.x, 0.0f, 1.0f, 0.0f, effect->pos.y, 0.0f, 0.0f, 1.0f,
                      effect->pos.z);

            Mtx_RotateXS(&mtx, effect->rot.x, MTXMODE_APPLY);
            Mtx_RotateYSInline(&mtx, effect->rot.y, MTXMODE_APPLY);
            Mtx_RotateZS(&mtx, effect->rot.z, MTXMODE_APPLY);
            Mtx_Scale(&mtx, effect->scale, effect->scale, effect->scale);

            FUN_0020eac4(self->effectModels[i], 4, 0, 1.0f, 1.0f, 1.0f, 1.0f);
            if (self->effectModels[i] != NULL) {
                FUN_001fe898(self->effectModels[i], &mtx);
                FUN_0020a898(self->effectModels[i], 0);
            }
        }
    }
}

void EnBaguo_DrawBody(Actor* thisx, PlayState* play) {
    EnBaguo* self = (EnBaguo*)thisx;
    f32 alpha;

    FUN_0059c0d4(GET_PLAYER(play), (ModelMaterial*)self->actor.unk_17C, &self->actor.world.pos, 0.0f);
    alpha = FUN_003e2dc8(&self->actor);
    if (alpha < 1.0f) {
        FUN_001e4d54((ModelMaterial*)self->actor.unk_17C, 4);
        FUN_005e7c70((ModelMaterial*)self->actor.unk_17C, 4, alpha);
        FUN_001b6518((ModelMaterial*)self->actor.unk_17C, 1);
        ModelMaterial_SetUnk4F2((ModelMaterial*)self->actor.unk_17C, false);
    } else {
        FUN_001b6538((ModelMaterial*)self->actor.unk_17C, 4);
        FUN_005e7c70((ModelMaterial*)self->actor.unk_17C, 4, 1.0f);
        FUN_001b6518((ModelMaterial*)self->actor.unk_17C, 0);
        ModelMaterial_SetUnk4F2((ModelMaterial*)self->actor.unk_17C, true);
    }

    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, NULL, EnBaguo_PostLimbDraw, &self->actor, 0);
    EnBaguo_DrawEffects(self, play);
}
#endif
}
