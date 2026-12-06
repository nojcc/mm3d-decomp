/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Kin2_Fence/z_bg_kin2_fence.c. Function bodies unchanged but for `this`, which is `self` in
 * C++ as in zeldaret/oot3d. */
#include "game/actors/Bg_Kin2_Fence/z_bg_kin2_fence.h"

extern "C" {

static void BgKin2Fence_SetupDoNothing(BgKin2Fence* self) {
    self->actionFunc = BgKin2Fence_DoNothing;
    self->dyna.actor.world.pos.y = self->dyna.actor.home.pos.y + 58.0f;
}

void BgKin2Fence_RaiseFence(BgKin2Fence* self, PlayState* play) {
    if (Math_StepToF(&self->dyna.actor.world.pos.y, self->dyna.actor.home.pos.y + 58.0f, 5.0f)) {
        BgKin2Fence_SetupDoNothing(self);
    }
}

static void BgKin2Fence_SetupRaiseFence(BgKin2Fence* self) {
    self->actionFunc = BgKin2Fence_RaiseFence;
}

void BgKin2Fence_WaitBeforeOpen(BgKin2Fence* self, PlayState* play) {
    if (self->waitBeforeOpenTimer > 0) {
        self->waitBeforeOpenTimer -= 1;
    } else {
        BgKin2Fence_SetupRaiseFence(self);
    }
}
}
