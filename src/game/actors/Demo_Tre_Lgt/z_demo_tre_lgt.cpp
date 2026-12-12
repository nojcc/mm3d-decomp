/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Demo_Tre_Lgt/z_demo_tre_lgt.c.
 * DemoTreLgt_Animate. `this` is `self`. The flash plays at world.pos, and the skeleton update is
 * FUN_005a916c, which takes the play state. */
#include "game/actors/Demo_Tre_Lgt/z_demo_tre_lgt.h"

#define NA_SE_EV_TRE_BOX_FLASH 0x10002DA

extern "C" {

void DemoTreLgt_Animate(DemoTreLgt* self, PlayState* play) {
    f32 curFrame = self->skelAnime.curFrame;

    if (curFrame < D_808E1490[self->animationType].unk4) {
        self->colorAlpha1 = 255;
    } else if (curFrame <= (D_808E1490[self->animationType].unk4 + D_808E1490[self->animationType].unk8)) {
        self->colorAlpha1 =
            ((D_808E1490[self->animationType].unk4 - curFrame) / D_808E1490[self->animationType].unk8) * 255 + 255;
    } else {
        self->colorAlpha1 = 0;
    }

    if (curFrame < D_808E1490[self->animationType].unkC) {
        self->colorAlpha2 = 255;
    } else if (curFrame < (D_808E1490[self->animationType].unkC + 10.0f)) {
        self->colorAlpha2 = ((D_808E1490[self->animationType].unkC - curFrame) / 10.0f) * 255 + 255;
    } else {
        self->colorAlpha2 = 0;
    }
    if (curFrame > 30.0f) {
        if (!(self->status & 1)) {
            self->status |= 1;
            Audio_PlaySfx_AtPos(&self->actor.world.pos, NA_SE_EV_TRE_BOX_FLASH);
        }
    }
    if (FUN_005a916c(&self->skelAnime, play)) {
        Actor_Kill(&self->actor);
    }
}
}
