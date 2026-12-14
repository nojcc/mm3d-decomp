/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Iknv_Doukutu/z_bg_iknv_doukutu.c.
 * BgIknvDoukutu_FillSpring, in its own unit so the matched functions in z_bg_iknv_doukutu.cpp stay as they are.
 * `this` is `self`. The rise is 1.7 at 30 frames a second. The water sound has SFX_FLAG folded in. */
#include "game/actors/Bg_Iknv_Doukutu/z_bg_iknv_doukutu.h"

#define NA_SE_EV_WATER_LEVEL_DOWN 0x10002B4

extern "C" {

void BgIknvDoukutu_FillSpring(BgIknvDoukutu* self, PlayState* play) {
    f32 waterLevelMax = self->dyna.actor.home.pos.y + 68.0f;

    self->dyna.actor.world.pos.y += 1.7f * 2.0f / 3.0f;
    if (waterLevelMax < self->dyna.actor.world.pos.y) {
        self->dyna.actor.world.pos.y = waterLevelMax;
        self->actionFunc = BgIknvDoukutu_DoNothing;
    }
    Audio_PlaySfx(NA_SE_EV_WATER_LEVEL_DOWN);
}
}
