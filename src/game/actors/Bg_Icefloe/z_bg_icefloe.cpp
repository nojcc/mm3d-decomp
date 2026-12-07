/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Icefloe/z_bg_icefloe.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's melt: func_80AC4CF0
 * (static: MM3D inlines it) sets the timer to 75 where mm's sets 50 (20 fps to 30 fps). The bob's sine step stays
 * M_PIf / 30. */
#include "game/actors/Bg_Icefloe/z_bg_icefloe.h"

extern "C" {

static void func_80AC4CF0(BgIcefloe* self) {
    self->timer = 75;
    Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_ICE_MELT_LEVEL);
    self->actionFunc = func_80AC4D2C;
}

void func_80AC4C34(BgIcefloe* self, PlayState* play) {
    WaterBox* waterBox;

    self->timer--;
    if ((self->timer == 0) ||
        !BgCheck_GetWaterSurfaceNoBgId(play, &play->colCtx, self->dyna.actor.world.pos.x, self->dyna.actor.world.pos.z,
                                       &self->dyna.actor.home.pos.y, &waterBox)) {
        func_80AC4CF0(self);
    } else {
        self->dyna.actor.world.pos.y =
            (Math_SinF(self->timer * (M_PIf / 30)) * 3.0f) + (self->dyna.actor.home.pos.y + 10.0f);
    }
}
}
