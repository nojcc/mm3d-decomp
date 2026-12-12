/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Wiz_Fire/z_en_wiz_fire.c.
 * EnWiz_SetupSmallFlame. `this` is `self`. The timer is FUN_001f7488(50, 50), mm's Rand_S16Offset(50, 50). */
#include "game/actors/En_Wiz_Fire/z_en_wiz_fire.h"

extern "C" {

void EnWiz_SetupSmallFlame(EnWizFire* self, PlayState* play) {
    self->targetScale = 0.02f;
    self->timer = FUN_001f7488(50, 50);
    self->scaleMod.x = Rand_CenteredFloat(1.0f) * 0.007f;
    self->scaleMod.y = Rand_CenteredFloat(1.0f) * 0.005f;
    self->scaleMod.z = Rand_CenteredFloat(1.0f) * 0.007f;
    self->actionFunc = EnWiz_SmallFlame;
}
}
