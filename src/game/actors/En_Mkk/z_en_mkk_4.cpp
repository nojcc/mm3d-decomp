/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Mkk/z_en_mkk.c.
 * EnMkk_Draw. mm's `this` is `self`. MM3D's: FUN_0059c0d4 lights the material (0x39F8EC), both alphas are scaled by
 * FUN_003e2dc8 (0x39F8F4), nothing is drawn when the actor's is 0 or less (0x39F934), the alphas are those of the
 * material's colours 0 (from D_00624DE8, where mm sets a prim colour from D_80A4F7C4) and 4, and a skeleton is drawn
 * once. mm draws display lists instead, and two smaller copies when params is 0. */
#include "game/actors/En_Mkk/z_en_mkk.h"

extern "C" {

void EnMkk_Draw(Actor* thisx, PlayState* play) {
    EnMkk* self = (EnMkk*)thisx;

    if (self->actor.projectedPos.z > 0.0f) {
        FUN_0059c0d4(GET_PLAYER(play), (ModelMaterial*)self->actor.unk_17C, &self->actor.world.pos, 0.0f);

        f32 ratio = FUN_003e2dc8(&self->actor);
        f32 alpha = self->alpha / 255.0f * ratio;
        f32 primAlpha = D_00624DE8[self->primColorSelect] / 255.0f * ratio;

        if (alpha <= 0.0f) {
            return;
        }
        ModelMaterial_SetUnk4F2((ModelMaterial*)self->actor.unk_17C, true);
        FUN_005e7cdc((ModelMaterial*)self->actor.unk_17C, 0, 1.0f, 1.0f, 1.0f, primAlpha);
        FUN_001e4d54((ModelMaterial*)self->actor.unk_17C, 0);
        FUN_005e7cdc((ModelMaterial*)self->actor.unk_17C, 4, 1.0f, 1.0f, 1.0f, alpha);
        FUN_001e4d54((ModelMaterial*)self->actor.unk_17C, 4);
        SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_002f0560, FUN_002bcd28, &self->actor, 1);
    }
}
}
