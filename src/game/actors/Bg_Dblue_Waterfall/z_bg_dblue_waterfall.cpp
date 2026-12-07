/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Dblue_Waterfall/z_bg_dblue_waterfall.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's frame counts and
 * steps (past 86 and under 75 frames for mm's 58 and 50; alpha steps of 3 for mm's 5), with a fountain sound MM3D plays
 * once the water is more than half visible. */
#include "game/actors/Bg_Dblue_Waterfall/z_bg_dblue_waterfall.h"

extern "C" {

void func_80B84F20(BgDblueWaterfall* self, PlayState* play) {
    self->unk_19C--;

    if (self->unk_19C > 0) {
        if (self->unk_19C > 86) {
            func_80B84348(self, play, 100.0f, -100.0f, 4.0f, -6.0f, 370.0f, 100.0f, 0xC);
        }

        if (self->unk_19C < 75) {
            if (self->unk_19E < 252) {
                self->unk_19E += 3;
            } else {
                self->unk_19E = 255;
            }
        }

        if (self->unk_19F > 3) {
            self->unk_19F -= 3;
        } else {
            self->unk_19F = 0;
        }

        Actor_PlaySfx_Flagged(&self->actor, NA_SE_EV_ICE_MELT_LEVEL);
    } else {
        if (self->unk_1A3) {
            CutsceneManager_Stop(self->csId);
        }
        func_80B8484C(self, play);
    }

    if (self->unk_19E > 128) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_FOUNTAIN);
    }
}
}
