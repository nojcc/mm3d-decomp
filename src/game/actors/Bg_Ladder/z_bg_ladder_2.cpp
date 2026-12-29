/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Ladder/z_bg_ladder.c.
 * BgLadder_Draw. `this` is `self`. MM3D draws the ladder's model with the actor's matrix and fades it through the
 * material, where mm builds a display list; it calls FUN_0059c0d4 with the player, and FUN_003e2dc8 scales the alpha.
 * The game reads the alpha ahead of both calls (0x41B2EC), so a local holds it. */
#include "game/actors/Bg_Ladder/z_bg_ladder.h"

extern "C" {

#ifdef NON_MATCHING
// 13 words off: the registers of the material and the alpha.
void BgLadder_Draw(Actor* thisx, PlayState* play) {
    BgLadder* self = (BgLadder*)thisx;
    Mtx34 mtx(self->dyna.actor.modelMtx);
    s16 alpha = self->alpha;
    ModelMaterial* material = (ModelMaterial*)self->dyna.actor.unk_17C;
    s32 drawAlpha;

    FUN_0059c0d4(GET_PLAYER(play), material, &self->dyna.actor.world.pos, 0.0f);
    drawAlpha = alpha * (1.0f / 255.0f) * FUN_003e2dc8(thisx) * 255.0f;

    if (drawAlpha == 255) {
        FUN_001e4d54(material, 4);
        FUN_005e7cdc(material, 4, 1.0f, 1.0f, 1.0f, 1.0f);
        FUN_001b6518(material, 0);
        if (self->model != NULL) {
            FUN_001fe898(self->model, &mtx);
            FUN_0020a898(self->model, 0);
        }
    } else {
        Color_RGBAf color = D_00622084;

        color.a = drawAlpha * (1.0f / 255.0f);
        FUN_001e4d54(material, 4);
        FUN_001e4a8c(material, 4, &color);
        ModelMaterial_SetUnk4F2(material, false);
        FUN_001b6518(material, 1);
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 1);
    }
}
#endif
}
