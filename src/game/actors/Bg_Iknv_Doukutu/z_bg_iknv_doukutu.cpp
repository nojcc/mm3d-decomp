/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Iknv_Doukutu/z_bg_iknv_doukutu.c.
 * BgIknvDoukutu_FadeInWater. `this` is `self`. The water fades in by 0.05 * 2/3 a frame, mm's 0.05, and is
 * clamped to 1. BgIknvDoukutu_Dry starts the fade when its cue's id is 2. */
#include "game/actors/Bg_Iknv_Doukutu/z_bg_iknv_doukutu.h"

extern "C" {

void BgIknvDoukutu_FadeInWater(BgIknvDoukutu* self, PlayState* play) {
    if (Cutscene_IsCueInChannel(play, self->cueType) &&
        (play->csCtx.actorCues[Cutscene_GetCueChannel(play, self->cueType)]->id == 3)) {
        self->actionFunc = BgIknvDoukutu_FillSpring;
    }

    if (self->opacity < 0.95f) {
        self->opacity += 0.05f * (2.0f / 3.0f);
        if (self->opacity > 1.0f) {
            self->opacity = 1.0f;
        }
    }
}

void BgIknvDoukutu_Dry(BgIknvDoukutu* self, PlayState* play) {
    if (Cutscene_IsCueInChannel(play, self->cueType) &&
        (play->csCtx.actorCues[Cutscene_GetCueChannel(play, self->cueType)]->id == 2)) {
        self->actionFunc = BgIknvDoukutu_FadeInWater;
    }
}
}
