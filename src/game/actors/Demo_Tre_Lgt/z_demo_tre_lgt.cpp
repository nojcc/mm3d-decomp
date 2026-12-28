/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Demo_Tre_Lgt/z_demo_tre_lgt.c.
 * DemoTreLgt_Animate. `this` is `self`. The flash plays at world.pos, and the skeleton update is
 * FUN_005a916c, which takes the play state. DemoTreLgt_Wait is NON_MATCHING: its Animation_OnFrame is FUN_004cfac0
 * with 2/3, the chest's frame comes from FUN_004ab850, and SkelCurve_SetAnim is FUN_005a901c with no morph.
 * FUN_004990f4 is mm's DemoTreLgt_Update; mm's sActionFuncs is read from the game's data at 0x668C04
 * (sDemoTreLgtActionFuncs). */
#include "game/actors/Demo_Tre_Lgt/z_demo_tre_lgt.h"

#include "game/actors/En_Box/z_en_box.h"

#define NA_SE_EV_TRE_BOX_FLASH 0x10002DA

#define DEMO_TRE_LGT_ACTION_ANIMATE 1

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

#ifdef NON_MATCHING
// 10 words off: the game reaches sAnimations at -0x10 from D_808E1490's address, as one unit's data does; with the two
// tables extern, armcc loads a second literal. Matches once the unit's data comes from C.
static void DemoTreLgt_SetupAnimate(DemoTreLgt* self, PlayState* play, f32 frame) {
    self->action = DEMO_TRE_LGT_ACTION_ANIMATE;
    FUN_005a901c(&self->skelAnime, D_00668BFC[self->animationType], 1.0f,
                 D_808E1490[self->animationType].unk4 + D_808E1490[self->animationType].unk8, frame, 1.0f, 0.0f);
    FUN_005a916c(&self->skelAnime, play);
}

void DemoTreLgt_Wait(DemoTreLgt* self, PlayState* play) {
    EnBox* chest = (EnBox*)self->actor.parent;

    if (chest != NULL) {
        if (FUN_004cfac0(&chest->skelAnime, 10.0f, 2.0f / 3.0f)) {
            DemoTreLgt_SetupAnimate(self, play, FUN_004ab850(&chest->skelAnime));
        }
    }
}
#endif

void FUN_004990f4(Actor* thisx, PlayState* play) {
    DemoTreLgt* self = (DemoTreLgt*)thisx;

    sDemoTreLgtActionFuncs[self->action](self, play);
}
}
