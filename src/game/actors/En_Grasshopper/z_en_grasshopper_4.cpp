/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Grasshopper/z_en_grasshopper.c.
 * EnGrasshopper_SetupFly, in its own unit so the matched functions in the other units stay as they are.
 * `this` is `self`. The fly action is 0. */
#include "game/actors/En_Grasshopper/z_en_grasshopper.h"

extern "C" {

void EnGrasshopper_SetupFly(EnGrasshopper* self) {
    EnGrasshopper_ChangeAnim(self, DRAGONFLY_ANIM_FLY);
    self->baseFlyHeight = Rand_CenteredFloat(50.0f) + self->flyingHomePos.y;
    self->action = DRAGONFLY_ACTION_FLY;
    self->actionFunc = EnGrasshopper_Fly;
}
}
